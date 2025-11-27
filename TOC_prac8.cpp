#include <iostream>
#include <string>
#include <stack>
#include <algorithm>
#include <vector>

using namespace std;

// Enumeration for states based on the provided PDA diagram
enum State {
    Q0, // Initial state, Reading 'w' part (Pushing onto stack)
    Q1, // After reading 'X', Reading 'wR' part (Popping and Matching)
    QF, // Final/Accepting state
    TRAP // Non-accepting state for invalid transitions
};

bool simulate_pda(const string& input) {
    stack<char> pda_stack;
    pda_stack.push('Z');
    State current_state = Q0;
    int index = 0;
    
    while (current_state != TRAP && (index <= input.length() || current_state != Q1)) {
       
        char input_symbol = (index < input.length()) ? input[index] : 'E';
        char stack_top = pda_stack.empty() ? ' ' : pda_stack.top();
        
        bool transition_occurred = false;

        if (current_state == Q0) {
            if (input_symbol == 'a' || input_symbol == 'b') {
                // Transitions in Q0: (q0, a/b, S) -> (q0, a/b S) where S is stack top
                // Pushing the current input symbol onto the stack.
                char symbol_to_push = input_symbol;
                pda_stack.push(symbol_to_push);
                index++;
                transition_occurred = true;
            } else if (input_symbol == 'X') {
                // Transition Q0 -> Q1: (q0, X, S) -> (q1, S) where S is stack top
                // Reads the center marker 'X' and transitions to matching phase. Stack content is unchanged.
                if (stack_top == 'a' || stack_top == 'b' || stack_top == 'Z') {
                    current_state = Q1;
                    index++;
                    transition_occurred = true;
                }
            } else if (input_symbol == 'E' && stack_top == 'Z' && index == 0) {
                // Special case: empty string w, resulting in X only, not accepted by this design (w must be in {a,b}*)
                // and the minimal accepted string is 'X' (w=epsilon) -> this PDA accepts by final state
                // However, the rule requires 'X' to be consumed, so only proceed if 'X' was the only symbol.
                // If input is empty string "", it should reject as 'X' is a required symbol in wXwR.
                break; 
            }
        }
        
        else if (current_state == Q1) {
            if ((input_symbol == 'a' && stack_top == 'a') || (input_symbol == 'b' && stack_top == 'b')) {
                // Transitions in Q1: (q1, a/b, a/b) -> (q1, epsilon)
                // Matching the input symbol with the stack top and popping.
                pda_stack.pop();
                index++;
                transition_occurred = true;
            } else if (input_symbol == 'E' && stack_top == 'Z') {
                // Epsilon Transition to QF: (q1, epsilon, Z) -> (qF, Z)
                // If all input is consumed (index == input.length()) and Z0 is at the top, transition to final state.
                if (index == input.length()) {
                    current_state = QF;
                    transition_occurred = true;
                }
            }
        }

        // If no valid transition occurred in the current state/input/stack configuration, it's a rejection.
        if (!transition_occurred) {
            current_state = TRAP;
        }

        if (current_state == QF) break;
    }

    // Final acceptance condition: reached the final state QF
    return current_state == QF;
}

int main() {
    string input;

    cout << "PDA Simulator for L = { wXwR | w in {a, b}* } \n";
    cout << "Example accepted strings: 'aXa', 'bXb', 'abXba', 'aaXaa'\n";
    cout << "Example rejected strings: 'aXb', 'aaXb', 'aXaa'\n";

    while (true) {
        cout << "\nEnter a string over {a, b, X} (or type 'exit' to quit): ";
        getline(cin, input);

        if (input == "exit" || input == "quit") {
            break;
        }
        if (input.empty()) {
            cout << "Input string: \"Epsilon\"\nSTATUS: REJECTED (String cannot be empty in this language).\n";
            continue;
        }
        
        bool invalid_char = false;
        for (size_t i = 0; i < input.length(); ++i) {
            char c = input[i];
             if (c != 'a' && c != 'b' && c != 'X') {
                invalid_char = true;
                break;
            }
        }
        if (invalid_char) {
            cout << "Input string: \"" << input << "\"\nSTATUS: REJECTED (Contains invalid characters. Only 'a', 'b', and 'X' are allowed).\n";
            continue;
        }

        bool accepted = simulate_pda(input);

        cout << "\nInput string: \"" << input << "\"\n";
        if (accepted) {
            cout << "STATUS: ACCEPTED! (The string is in the language wXwR)" << endl;
        } else {
            cout << "STATUS: REJECTED! (The string does not match the required pattern)" << endl;
        }
    }

    cout << "\nSimulation ended. \n";
    return 0;
}
