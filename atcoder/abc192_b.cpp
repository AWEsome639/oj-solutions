#include <bits/stdc++.h>
using namespace std;

// Check if a string is hard-to-read as per the problem statement
int main() {
    string S;
    cin >> S;
    int n = S.size();
    for (int i = 0; i < n; ++i) {
        if ((i % 2 == 0 && !islower(S[i])) || (i % 2 == 1 && !isupper(S[i]))) {
            cout << "No" << endl;
            return 0;
        }
    }
    cout << "Yes" << endl;
    return 0;
}
