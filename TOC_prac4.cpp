#include <iostream>
#include <string>

using namespace std;

// Enumeration for states: Q0 (Start), Q1 (Read 'a', needs 'b'), Q2 (Final, ends in 'b'), QT (Trap)
enum State {
    Q0, 
    Q1, 
    Q2, 
    QT  
};

State transition(State current_state, char symbol) {
    if (symbol != 'a' && symbol != 'b') {
        return QT; 
    }

    switch (current_state) {
        case Q0:
            // Must start with 'a' to proceed.
            if (symbol == 'a') return Q1;
            if (symbol == 'b') return QT; // Trap: rejects strings starting with 'b'
            break;
        case Q1:
            // Q1 means the string started with 'a' and is not yet accepted.
            if (symbol == 'a') return Q1; 
            if (symbol == 'b') return Q2; // Moves to final state when 'b' is read.
            break;
        case Q2:
            // Q2 is the Final state, string currently ends in 'b'.
            if (symbol == 'a') return Q1; // Moves back to Q1 if 'a' is read (no longer ends in 'b').
            if (symbol == 'b') return Q2; // Stays in final state (still ends in 'b').
            break;
        case QT:
            // Stays in the Trap state forever once entered.
            return QT; 
    }
    return QT;
}

bool simulate_fa(const string& input) {
    State current_state = Q0; // Start at the initial state

    for (size_t i = 0; i < input.length(); ++i) {
        char symbol = input[i];
        current_state = transition(current_state, symbol);
        
        if (current_state == QT) {
            break; 
        }
    }

    return current_state == Q2;
}

int main() {
    string input;

   
    cout << " DFA Simulator for Language L = a(a+b)*b \n";
    cout << "Accepted strings must start with 'a' and end with 'b', with length >= 2.\n";

    while (true) {
        cout << "\nEnter a string over {a, b} (or type 'exit' to quit): ";
        if (!getline(cin, input)) {
            break; // Handle EOF
        }

        if (input == "exit" || input == "quit") {
            break;
        }
        
        if (input.empty()) {
            cout << "STATUS: REJECTED! (Empty string not in L)\n";
            continue;
        }
        bool accepted = simulate_fa(input);

        cout << "Input string: \"" << input << "\"\n";
        if (accepted) {
            cout << "STATUS: ACCEPTED!\n";
        } else {
            cout << "STATUS: REJECTED!\n";
        }
    }

    cout << "\nSimulation ended.\n";
    return 0;
}
