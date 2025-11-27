#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// Enumeration for states
enum State {
    Q0, // Initial state, mark 'a'
    Q1, // Find and mark 'b'
    Q2, // Find and mark 'c'
    Q3, // Sweep left
    Q4, // Final check (after all 'a's are marked)
    Q5, // Accept state
    TRAP // Reject state for invalid transitions
};

const char BLANK = 'B';
const int TAPE_SIZE = 100; //tape sizw

State tm_step(vector<char>& tape, int& head_pos, State current_state) {
    if (head_pos < 0 || head_pos >= tape.size()) {
        return TRAP;
    }

    char read_symbol = tape[head_pos];
    char write_symbol = read_symbol; 
    char move = 'S'; // Default: stay
    State next_state = TRAP;

    // --- State Transitions (Based on the a^n b^n c^n TM Diagram) ---
    switch (current_state) {
        case Q0:
            if (read_symbol == 'a') {
                write_symbol = 'X'; move = 'R'; next_state = Q1;
            } else if (read_symbol == 'Y') {
                write_symbol = 'Y'; move = 'R'; next_state = Q4;
            } else if (read_symbol == BLANK) {
                write_symbol = BLANK; move = 'L'; next_state = Q5;
            } else { next_state = TRAP; }
            break;

        case Q1:
            if (read_symbol == 'a') {
                write_symbol = 'a'; move = 'R'; next_state = Q1;
            } else if (read_symbol == 'Y') {
                write_symbol = 'Y'; move = 'R'; next_state = Q1;
            } else if (read_symbol == 'b') {
                write_symbol = 'Y'; move = 'R'; next_state = Q2;
            } else { next_state = TRAP; }
            break;

        case Q2:
            if (read_symbol == 'b') {
                write_symbol = 'b'; move = 'R'; next_state = Q2;
            } else if (read_symbol == 'Z') {
                write_symbol = 'Z'; move = 'R'; next_state = Q2;
            } else if (read_symbol == 'c') {
                write_symbol = 'Z'; move = 'L'; next_state = Q3;
            } else { next_state = TRAP; }
            break;

        case Q3:
            // Sweep Left to find the 'X' marker (beginning of the a-section)
            if (read_symbol == 'a') {
                write_symbol = 'a'; move = 'L'; next_state = Q3;
            } else if (read_symbol == 'Y') {
                write_symbol = 'Y'; move = 'L'; next_state = Q3;
            } else if (read_symbol == 'b') {
                write_symbol = 'b'; move = 'L'; next_state = Q3;
            } else if (read_symbol == 'Z') {
                write_symbol = 'Z'; move = 'L'; next_state = Q3;
            } else if (read_symbol == 'X') {
                write_symbol = 'X'; move = 'R'; next_state = Q0; // Go back to Q0 for the next cycle
            } else { next_state = TRAP; }
            break;

        case Q4:
            // Final check state after all 'a's are marked ('X')
            if (read_symbol == 'Y') {
                write_symbol = 'Y'; move = 'R'; next_state = Q4;
            } else if (read_symbol == 'Z') {
                write_symbol = 'Z'; move = 'R'; next_state = Q4;
            } else if (read_symbol == BLANK) {
                // If the entire tape is marked (X, Y, Z) and we hit a Blank, accept.
                write_symbol = BLANK; move = 'L'; next_state = Q5;
            } else { next_state = TRAP; } // Unmarked 'a', 'b', or 'c' found in Q4 means failure.
            break;

        case Q5: // Accept state
        case TRAP: // Reject state
            next_state = current_state; // Stay put
            break;
    }

    
    tape[head_pos] = write_symbol;
    if (move == 'R') {
        head_pos++;
    } else if (move == 'L') {
        head_pos--;
    }

    return next_state;
}

bool simulate_tm(const string& input) {
    if (input.empty()) return false; // L = {a^n b^n c^n | n > 0} does not include epsilon.

    vector<char> tape(TAPE_SIZE, BLANK);
    for (size_t i = 0; i < input.length(); ++i) {
        tape[i] = input[i];
    }

    State current_state = Q0;
    int head_pos = 0; 
    int max_steps = 5000; 

    for (int step = 0; step < max_steps; ++step) {
        if (current_state == Q5) {
            return true; // Accepted
        }
        if (current_state == TRAP || head_pos < 0 || head_pos >= TAPE_SIZE) {
            return false; // Rejected (Trapped or ran off the tape)
        }

        current_state = tm_step(tape, head_pos, current_state);
    }

    // If max steps reached, assume rejection (non-halting/looping)
    return false;
}

int main() {
    string input;

    cout << " Turing Machine Simulator for L = { a^n b^n c^n | n > 0 } \n";
    cout << "Example accepted strings: 'abc', 'aabbcc', 'aaabbbccc'\n";
    cout << "Example rejected strings: 'aabcc', 'abbc', 'aBc', 'abcB'\n";

    while (true) {
        cout << "\nEnter a string over {a, b, c} (or type 'exit' to quit): ";
        getline(cin, input);

        if (input == "exit" || input == "quit") {
            break;
        }
        
        // Input validation (n > 0 requires at least one of each: a, b, c)
        if (input.empty() || input.length() < 3) {
            cout << "Input string: \"" << input << "\"\nSTATUS: REJECTED (Minimum accepted length is 3: 'abc').\n";
            continue;
        }
        
        bool invalid_char = false;
        for (size_t i = 0; i < input.length(); ++i) {
            char c = input[i];
            if (c != 'a' && c != 'b' && c != 'c') {
                invalid_char = true;
                break;
            }
        }
        if (invalid_char) {
            cout << "Input string: \"" << input << "\"\nSTATUS: REJECTED (Contains invalid characters. Only 'a', 'b', and 'c' are allowed).\n";
            continue;
        }

        bool accepted = simulate_tm(input);

        cout << "\nInput string: \"" << input << "\"\n";
        if (accepted) {
            cout << "STATUS: ACCEPTED! (The string is in the language a^n b^n c^n)" << endl;
        } else {
            cout << "STATUS: REJECTED! (The string does not match the required pattern)" << endl;
        }
    }

    cout << "\nSimulation ended.\n";
    return 0;
}
