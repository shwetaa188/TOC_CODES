#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;


void simulate_fa(const string& input) {
    int n = input.length();

    cout << "\n FA Simulation (L1: c1c2 = c_n-1c_n) \n";
    cout << "Input String: " << input << "\n";
    cout << "Length (n): " << n << "\n";

    if (n < 4) {
        cout << "Condition 1 (Length >= 4): FAILED\n";
        cout << "Result: REJECTED. String is too short.\n";
        return;
    }

    char c1 = input[0];
    char c2 = input[1];
    char cn_1 = input[n - 2];
    char cn = input[n - 1];

    cout << "Condition 1 (Length >= 4): PASSED\n";
    cout << "First two characters (c1c2): " << c1 << c2 << "\n";
    cout << "Last two characters (c_n-1 c_n): " << cn_1 << cn << "\n";

    if (c1 == cn_1 && c2 == cn) {
        cout << "Condition 2 (c1c2 = c_n-1c_n): PASSED\n";
        cout << "Result: ACCEPTED!\n";
    } else {
        cout << "Condition 2 (c1c2 = c_n-1c_n): FAILED\n";
        cout << "Result: REJECTED. End characters do not match start characters.\n";
    }
    cout << "\n";
}

int main() {
    string user_input;
    cout << "Please enter a string over {a, b} to test the FA: ";
    
    cin >> user_input;

    simulate_fa(user_input);

    return 0;
}
