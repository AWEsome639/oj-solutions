#include <bits/stdc++.h>
using namespace std;

// Repeat the input string S until length 6 is reached
int main() {
    string S;
    cin >> S;
    int len = S.size();
    string res;
    // Repeat S enough times to reach at least length 6
    while ((int)res.size() < 6) {
        res += S;
    }
    // Output the first 6 characters
    cout << res.substr(0, 6) << endl;
    return 0;
}
