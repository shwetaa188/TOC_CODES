#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// Enumeration for states
enum State {
    Q0, // Move right to the end of the input
    Q1, // Sweep left, flipping 1->0 and looking for the first 0 or Blank
    Q3, // Sweep left back to the start
    QF, // Accept state (Halt)
    TRAP // Reject state for invalid transitions (shouldn't happen with {0, 1})
};

const char BLANK = 'B';
const int TAPE_SIZE = 1000; 
State tm_step(vector<char>& tape, int& head_pos, State current_state) {
    if (head_pos < 0 || head_pos >= tape.size()) {
        return TRAP; 
    }

    char read_symbol = tape[head_pos];
    char write_symbol = read_symbol; // Default: write what you read
    char move = 'S'; // Default: stay
    State next_state = TRAP;

    switch (current_state) {
        case Q0:
            if (read_symbol == '1') {
                write_symbol = '1'; move = 'R'; next_state = Q0;
            } else if (read_symbol == '0') {
                write_symbol = '0'; move = 'R'; next_state = Q0;
            } else if (read_symbol == BLANK) {
                write_symbol = BLANK; move = 'L'; next_state = Q1;
            } else { next_state = TRAP; }
            break;

        case Q1:
            if (read_symbol == '1') {
                write_symbol = '0'; move = 'L'; next_state = Q1; 
            } else if (read_symbol == '0') {
                write_symbol = '1'; move = 'L'; next_state = Q3; 
            } else if (read_symbol == BLANK) {
                write_symbol = '1'; move = 'L'; next_state = Q3; 
            } else { next_state = TRAP; }
            break;

        case Q3:
            if (read_symbol == '0' || read_symbol == '1') {
                write_symbol = read_symbol; move = 'L'; next_state = Q3;
            } else if (read_symbol == BLANK) {
                write_symbol = BLANK; move = 'R'; next_state = QF;
            } else { next_state = TRAP; }
            break;

        case QF: 
        case TRAP:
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

string simulate_tm(const string& input) {
    if (input.empty()) return "Error: Input cannot be empty.";
   for (size_t i = 0; i < input.length(); ++i) {
        char c = input[i];
        if (c != '0' && c != '1') {
            return "Error: Input must be a valid binary string (only '0' and '1').";
        }
    }
    
    vector<char> tape(TAPE_SIZE, BLANK);
    int input_len = input.length();
    
    if (input_len >= TAPE_SIZE - 2) {
         return "Error: Input string is too long for the simulated tape.";
    }
    for (int i = 0; i < input_len; ++i) {
        tape[i + 1] = input[i];
    }

    State current_state = Q0;
    int head_pos = 1; 
    int max_steps = 10000; 

    for (int step = 0; step < max_steps; ++step) {
        if (current_state == QF) {
            break; 
        }
        if (current_state == TRAP || head_pos < 0 || head_pos >= TAPE_SIZE) {
            return "Error: Simulation halted in a non-accepting state or ran off tape.";
        }

        current_state = tm_step(tape, head_pos, current_state);
    }

    if (current_state != QF) {
        return "Error: Simulation exceeded maximum steps (non-halting detected).";
    }

    int start_index = head_pos;
    string result = "";
    while (start_index < TAPE_SIZE && tape[start_index] != BLANK) {
        result += tape[start_index];
        start_index++;
    }

    if (result.empty() && input == "0") return "1"; 
    
    int final_start = 0;
    while(final_start < TAPE_SIZE && tape[final_start] == BLANK) {
        final_start++;
    }
    result = "";
    int current_idx = final_start;
    while (current_idx < TAPE_SIZE && tape[current_idx] != BLANK) {
        result += tape[current_idx];
        current_idx++;
    }

    return result;
}

int main() {
    string input;

    cout << " Turing Machine Simulator for Binary Increment (N + 1) \n";
    cout << "Examples: '0' -> '1', '1' -> '10', '101' -> '110', '111' -> '1000'\n";

    while (true) {
        cout << "\nEnter a binary string (0s and 1s) (or type 'exit' to quit): ";
        getline(cin, input);

        if (input == "exit" || input == "quit") {
            break;
        }
        string result = simulate_tm(input);
        cout << "\nInput string: \"" << input << "\"\n";
        
        if (result.substr(0, 5) == "Error") {
             cout << "STATUS: REJECTED! (" << result << ")\n";
        } else {
            cout << "RESULT (N + 1): \"" << result << "\"\n";
            cout << "STATUS: ACCEPTED! (Operation completed successfully)" << endl;
        }
    }

    cout << "\nSimulation ended.\n";
    return 0;
}
