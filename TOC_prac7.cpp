#include <iostream>
#include <string>
#include <stack>
#include <algorithm>
#include <vector>

using namespace std;

// Enumeration for states
enum State {
    Q0, // Pushing 'a's onto the stack
    Q1, // Popping 'a's off the stack for 'b's
    Q2  // Final/Accepting state (reached after consuming Z0)
};

string stack_to_string(const stack<char>& s) {
    stack<char> temp = s;
    string result = "";
    while (!temp.empty()) {
        result += temp.top();
        temp.pop();
    }
    // Reverse the string to show stack top on the right (standard representation)
    reverse(result.begin(), result.end());
    if (result.empty()) return "[Empty]";
    return result;
}


bool simulate_pda(const string& input) {
    stack<char> pda_stack;
    pda_stack.push('Z');
    State current_state = Q0;
    int index = 0;
    

    while (index <= input.length()) {
        char input_symbol = (index < input.length()) ? input[index] : 'E'; // 'E' for epsilon
        char stack_top = pda_stack.empty() ? ' ' : pda_stack.top();

        
        bool transition_found = false;

        //  Q0 Transitions (Push 'a's) 
        if (current_state == Q0) {
            if (input_symbol == 'a') {
                if (stack_top == 'Z') {
                    // Rule: (q0, a, Z) -> (q0, aZ)
                    pda_stack.pop();
                    pda_stack.push('Z'); 
                    pda_stack.push('a');
                    // cout << " " << index + 1 << "    | " << current_input_left.substr(1) << " | Q0            | " << stack_top << "         | " << stack_to_string(pda_stack) << "       | (a, Z -> aZ)\n";
                    index++;
                    transition_found = true;
                } else if (stack_top == 'a') {
                    // Rule: (q0, a, a) -> (q0, aa)
                    pda_stack.push('a');
                    // cout << " " << index + 1 << "    | " << current_input_left.substr(1) << " | Q0            | " << stack_top << "         | " << stack_to_string(pda_stack) << "       | (a, a -> aa)\n";
                    index++;
                    transition_found = true;
                }
            } else if (input_symbol == 'b' && stack_top == 'a') {
                // Rule: (q0, b, a) -> (q1, epsilon)
                pda_stack.pop();
                current_state = Q1;
                // cout << " " << index + 1 << "    | " << current_input_left.substr(1) << " | Q1            | " << stack_top << "         | " << stack_to_string(pda_stack) << "       | (b, a -> Epsilon) -> q1\n";
                index++;
                transition_found = true;
            }
        }

        //  Q1 Transitions (Pop 'a's with 'b's) 
        else if (current_state == Q1) {
            if (input_symbol == 'b' && stack_top == 'a') {
                // Rule: (q1, b, a) -> (q1, epsilon)
                pda_stack.pop();
                // cout << " " << index + 1 << "    | " << current_input_left.substr(1) << " | Q1            | " << stack_top << "         | " << stack_to_string(pda_stack) << "       | (b, a -> Epsilon)\n";
                index++;
                transition_found = true;
            } else if (input_symbol == 'E' && stack_top == 'Z') {
                // Epsilon Rule: (q1, Epsilon, Z) -> (q2, Z)
                if (index == input.length()) {
                    current_state = Q2;
                    // cout << " " << index << " (E) | " << current_input_left << " | Q2 (Final)    | " << stack_top << "         | " << stack_to_string(pda_stack) << "       | (E, Z -> Z) -> q2\n";
                    transition_found = true;
                    index++; // Force loop to end
                }
            }
        }
        
        //  End Simulation if no transition is found
        if (!transition_found) {
            // If the loop hasn't ended and no valid transition was found, it's rejected.
            // if (index <= input.length() && current_state != Q2) {
            //     cout << " FAILED! | " << current_input_left << " | -- REJECT -- | " << stack_top << "         | " << stack_to_string(pda_stack) << "       | No valid transition.\n";
            // }
            break;
        }
    }

    // cout << \n";

    // Final acceptance condition: reached the final state Q2
    return current_state == Q2;
}

int main() {
    string input;

    while (true) {
        cout << "\nEnter a string over {a, b} (e.g., 'aabbb' or 'aabb') to test the a^n b^n PDA (or type 'exit' to quit): ";
        getline(cin, input);

        if (input == "exit" || input == "quit") {
            break;
        }
        
        if (input.empty()) {
            cout << "\nInput string: \"Epsilon\"" << endl;
            cout << "STATUS: REJECTED! (The language a^n b^n for n>=1 does not accept the empty string.)" << endl;
            continue;
        }

        bool accepted = simulate_pda(input);

        cout << "\nInput string: \"" << input << "\"" << endl;
        if (accepted) {
            cout << "STATUS: ACCEPTED! (The string is of the form a^n b^n, n>=1)" << endl;
        } else {
            cout << "STATUS: REJECTED! (The string does not match the required pattern)" << endl;
        }
    }

    cout << "\nSimulation ended. \n";
    return 0;
}
