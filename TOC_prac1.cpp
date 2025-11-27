#include <iostream>
#include <string>

using namespace std;

void q0(const string& w, int i);
void q1(const string& w, int i);
void q2(const string& w, int i);
void q3(const string& w, int i);

void transition_q(const string& w, int i, const string& state_name, bool is_final,
                void (*next_state_0)(const string&, int),
                void (*next_state_1)(const string&, int)) {
    
    cout << "Current State: " << state_name << endl;

    if (i == w.length()) {
        if (is_final) {
            cout << "String Accepted (ended in final state " << state_name << ")." << endl;
        } else {
            cout << "String Rejected (ended in non-final state " << state_name << ")." << endl;
        }
        return;
    }

    char symbol = w[i];
    cout << "Processing symbol: " << symbol << endl;

    if (symbol == '0') {
        next_state_0(w, i + 1);
    } else if (symbol == '1') {
        next_state_1(w, i + 1);
    } else {
        cout << "Error: Invalid symbol '" << symbol << "'. String Rejected." << endl;
    }
}

void q0(const string& w, int i) {
    // q0 transitions: '0' -> q0, '1' -> q1
    transition_q(w, i, "q0", false, q0, q1);
}

void q1(const string& w, int i) {
    // q1 transitions: '0' -> q0, '1' -> q2
    transition_q(w, i, "q1", false, q0, q2);
}

void q2(const string& w, int i) {
    // q2 transitions: '0' -> q0, '1' -> q3
    transition_q(w, i, "q2", false, q0, q3);
}

void q3(const string& w, int i) {
    // q3 (Final) transitions: '0' -> q3, '1' -> q3
    transition_q(w, i, "q3", true, q3, q3);
}

int main() {
    string input_w;
    cout << " FA for Three Consecutive 1's " << endl;
    cout << "Enter a string over {0, 1}: ";
    cin >> input_w;

    // Start the simulation from the initial state q0 at index 0
    q0(input_w, 0);

    return 0;
}
