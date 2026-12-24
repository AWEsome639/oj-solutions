#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    vector<int> P(26);
    for (int i = 0; i < 26; ++i) {
        cin >> P[i];
    }
    string S;
    for (int i = 0; i < 26; ++i) {
        // P[i] is 1-based, so subtract 1 to get 0-based index
        S += char('a' + P[i] - 1);
    }
    cout << S << endl;
    return 0;
}
