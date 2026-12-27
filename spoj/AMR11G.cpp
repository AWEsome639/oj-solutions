#include <bits/stdc++.h>
using namespace std;

// AMR11G - Harry Potter and the corridor
// For each test case, check if there is any 'D' in the string

int main() {
    int T;
    cin >> T;
    while (T--) {
        string s;
        cin >> s;
        // If 'D' is found, output "You shall not pass!"
        if (s.find('D') != string::npos) {
            cout << "You shall not pass!" << endl;
        } else {
            cout << "Possible" << endl;
        }
    }
    return 0;
}
