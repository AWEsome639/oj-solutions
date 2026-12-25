#include <bits/stdc++.h>
using namespace std;

// Replace all contiguous occurrences of "na" with "nya"
int main() {
    int N;
    string S;
    cin >> N >> S;
    string res;
    for (int i = 0; i < N; ) {
        // Check if current and next character form "na"
        if (i + 1 < N && S[i] == 'n' && S[i + 1] == 'a') {
            res += "nya";
            i += 2;
        } else {
            res += S[i];
            i += 1;
        }
    }
    cout << res << endl;
    return 0;
}
