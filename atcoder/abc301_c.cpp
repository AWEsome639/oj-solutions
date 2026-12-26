#include <bits/stdc++.h>
using namespace std;

// Allowed letters to replace @
const string atcoder = "atcoder";

int main() {
    string S, T;
    cin >> S >> T;
    int n = S.size();

    // Count letters and @ in S and T
    vector<int> cntS(26, 0), cntT(26, 0);
    int atS = 0, atT = 0;

    for (int i = 0; i < n; ++i) {
        if (S[i] == '@') atS++;
        else cntS[S[i] - 'a']++;
        if (T[i] == '@') atT++;
        else cntT[T[i] - 'a']++;
    }

    // For each letter, check if we can match counts using @
    for (int i = 0; i < 26; ++i) {
        char c = 'a' + i;
        bool can_at = atcoder.find(c) != string::npos;
        if (cntS[i] == cntT[i]) continue;
        if (cntS[i] > cntT[i]) {
            int diff = cntS[i] - cntT[i];
            if (can_at) {
                if (atT < diff) {
                    cout << "No\n";
                    return 0;
                }
                atT -= diff;
            } else {
                cout << "No\n";
                return 0;
            }
        } else {
            int diff = cntT[i] - cntS[i];
            if (can_at) {
                if (atS < diff) {
                    cout << "No\n";
                    return 0;
                }
                atS -= diff;
            } else {
                cout << "No\n";
                return 0;
            }
        }
    }
    cout << "Yes\n";
    return 0;
}
