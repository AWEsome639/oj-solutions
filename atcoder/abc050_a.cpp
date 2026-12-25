#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Declare variables
    int A, B;
    char op;
    // Read input: integer, operator, integer
    cin >> A >> op >> B;
    // Check operator and compute result
    if (op == '+') {
        cout << (A + B) << endl;
    } else if (op == '-') {
        cout << (A - B) << endl;
    }
    // End of program
    return 0;
}
