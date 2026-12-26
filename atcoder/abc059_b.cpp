#include <bits/stdc++.h>
using namespace std;

// Compare two big integers given as strings
int main() {
    string A, B;
    cin >> A >> B;
    if (A.size() > B.size()) {
        cout << "GREATER" << endl;
    } else if (A.size() < B.size()) {
        cout << "LESS" << endl;
    } else {
        if (A > B) {
            cout << "GREATER" << endl;
        } else if (A < B) {
            cout << "LESS" << endl;
        } else {
            cout << "EQUAL" << endl;
        }
    }
    return 0;
}
