#include <iostream>
#include <string>
#include <map>
#include <vector>

using namespace std;

// Enumeration for states: Q_ab where a=parity of 'a's, b=parity of 'b's
// 0 = Even, 1 = Odd
enum State {
    Q00, // Even A, Even B (Initial and Final State)
    Q10, // Odd A, Even B
    Q01, // Even A, Odd B
    Q11  // Odd A, Odd B
};
string state_to_string(State s) {
    switch (s) {
        case Q00: return "q00 (Even A, Even B)";
        case Q10: return "q10 (Odd A, Even B)";
        case Q01: return "q01 (Even A, Odd B)";
        case Q11: return "q11 (Odd A, Odd B)";
    }
    return "Unknown";
}

State transition(State current_state, char symbol) {
    if (symbol != 'a' && symbol != 'b') {
        // If an invalid symbol is encountered, the state remains unchanged, 
        // and the input will be rejected in the calling function.
        return current_state; 
    }

    switch (current_state) {
        case Q00:
            if (symbol == 'a') return Q10; // Even A -> Odd A
            if (symbol == 'b') return Q01; // Even B -> Odd B
            break;
        case Q10:
            if (symbol == 'a') return Q00; // Odd A -> Even A
            if (symbol == 'b') return Q11; // Even B -> Odd B
            break;
        case Q01:
            if (symbol == 'a') return Q11; // Even A -> Odd A
            if (symbol == 'b') return Q00; // Odd B -> Even B
            break;
        case Q11:
            if (symbol == 'a') return Q01; // Odd A -> Even A
            if (symbol == 'b') return Q10; // Odd B -> Even B
            break;
    }
   
    return current_state; 
}

int simulate_fa(const string& input) {
    State current_state = Q00; 

    for (size_t i = 0; i < input.length(); ++i) {
        char symbol = input[i];

        if (symbol != 'a' && symbol != 'b') {
            return -1; 
        }

        current_state = transition(current_state, symbol);
    }

    return current_state == Q00 ? 1 : 0;
}

int main() {
    string input;

    while (true) {
        cout << "\nEnter a string over {a, b} for the EVEN-EVEN language (or type 'exit' to quit): ";
        getline(cin, input);

        if (input == "exit" || input == "quit") {
            break;
        }
        
        int result = simulate_fa(input);

        cout << "\nInput string: \"" << input << "\"" << endl;
        if (result == 1) {
            cout << "STATUS: ACCEPTED! (Number of 'a's is even AND number of 'b's is even)" << endl;
        } else if (result == 0) {
            cout << "STATUS: REJECTED! (Parity condition failed)" << endl;
        } else { // result == -1
            cout << "STATUS: REJECTED! (Input contains invalid characters other than 'a' or 'b')" << endl;
        }
    }

    cout << "\nSimulation ended.\n";
    return 0;
}
