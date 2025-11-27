#include <iostream>
#include <string>
#include <cstring> 

using namespace std;

bool accept_L1(const string& s) {
    int n = s.length();
    if (n < 4) return false;
    return (s[0] == s[n-2] && s[1] == s[n-1]);
}

enum State { Q0, Q1, Q2, QT };

State transition(State current_state, char symbol) {
    if (symbol != 'a' && symbol != 'b') return QT;

    switch(current_state) {
        case Q0:
            if (symbol == 'a') return Q1;
            return QT;
        case Q1:
            if (symbol == 'a') return Q1;
            if (symbol == 'b') return Q2;
            break;
        case Q2:
            if (symbol == 'a') return Q1;
            if (symbol == 'b') return Q2;
            break;
        case QT:
            return QT;
    }
    return QT;
}

bool accept_L2(const string& s) {
    State current = Q0;
    for (size_t i = 0; i < s.length(); i++) {
        char c = s[i]; 
        current = transition(current, c);
        if (current == QT) return false;
    }
    return (current == Q2);
}

bool accept_union(const string& s) {
    return accept_L1(s) || accept_L2(s);
}

bool accept_intersection(const string& s) {
    return accept_L1(s) && accept_L2(s);
}

bool accept_concatenation(const string& s) {
    int n = s.length();
    for (int split = 1; split < n; split++) {
        string prefix = s.substr(0, split);
        string suffix = s.substr(split);

        if (accept_L1(prefix) && accept_L2(suffix)) {
            return true;
        }
    }
    return false;
}

int main() {
    string input;
    cout << "Enter a string over {a, b}: ";
    cin >> input;

    cout << "\n RESULTS \n";
    cout << "L1: " << (accept_L1(input) ? "ACCEPTED" : "REJECTED") << endl;
    cout << "L2: " << (accept_L2(input) ? "ACCEPTED" : "REJECTED") << endl;
    cout << "L1 (Union) L2: " << (accept_union(input) ? "ACCEPTED" : "REJECTED") << endl;
    cout << "L1 (Intersection) L2: " << (accept_intersection(input) ? "ACCEPTED" : "REJECTED") << endl;
    cout << "L1 L2 (Concatenation): " << (accept_concatenation(input) ? "ACCEPTED" : "REJECTED") << endl;

    return 0;
}


