#include <bits/stdc++.h>
using namespace std;

// Check if the string S matches the postal code format
int main() {
    int A, B;
    string S;
    cin >> A >> B >> S;

    // Check length
    if ((int)S.size() != A + B + 1) {
        cout << "No" << endl;
        return 0;
    }

    // Check first A characters are digits
    for (int i = 0; i < A; ++i) {
        if (S[i] < '0' || S[i] > '9') {
            cout << "No" << endl;
            return 0;
        }
    }

    // Check (A+1)-th character is '-'
    if (S[A] != '-') {
        cout << "No" << endl;
        return 0;
    }

    // Check last B characters are digits
    for (int i = A + 1; i < A + B + 1; ++i) {
        if (S[i] < '0' || S[i] > '9') {
            cout << "No" << endl;
            return 0;
        }
    }

    cout << "Yes" << endl;
    return 0;
}
