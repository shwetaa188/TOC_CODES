#include <iostream>
#include <string>

using namespace std;

enum State { Q0, Q1, Q2_FINAL, Q3_FINAL, QT_TRAP };


void simulate_fa_2(const string& w) {
    State current_state = Q0;

    cout << " FA Simulation for (Exactly two 1's OR Exactly three 1's) " << endl;
    
    for (int i = 0; i < w.length(); ++i) {
        char symbol = w[i];
        
        cout << "Read: " << symbol << " | Current State: Q" 
             << (current_state == Q0 ? "0" : current_state == Q1 ? "1" : current_state == Q2_FINAL ? "2(F)" : current_state == Q3_FINAL ? "3(F)" : "T")
             << " -> ";

        if (symbol == '1') {
            switch (current_state) {
                case Q0: current_state = Q1; break;
                case Q1: current_state = Q2_FINAL; break;
                case Q2_FINAL: current_state = Q3_FINAL; break;
                case Q3_FINAL: current_state = QT_TRAP; break;
                case QT_TRAP: break; // Stay in trap
            }
        } else if (symbol == '0') {
            
        } else {
            cout << "\nError: Invalid symbol '" << symbol << "'. String Rejected." << endl;
            return;
        }

        cout << "New State: Q" 
             << (current_state == Q0 ? "0" : current_state == Q1 ? "1" : current_state == Q2_FINAL ? "2(F)" : current_state == Q3_FINAL ? "3(F)" : "T")
             << endl;
    }

    cout << "\n Final Check " << endl;

    // Check if the final state is one of the accepting states
    if (current_state == Q2_FINAL || current_state == Q3_FINAL) {
        cout << "Yay, String Accepted!!" << endl;
    } else {
        cout << "String Rejected!" << endl;
    }
}

int main() {
    string input_w;
    cout << "Enter a string over {0, 1}: ";
    cin >> input_w;

    simulate_fa_2(input_w);

    return 0;
}
