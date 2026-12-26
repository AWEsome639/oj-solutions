#include <bits/stdc++.h>
using namespace std;

// This function checks if it's possible to assign nicknames according to the problem statement.
int main() {
    int N;
    cin >> N;
    vector<string> s(N), t(N);
    for (int i = 0; i < N; ++i) {
        cin >> s[i] >> t[i];
    }

    // For each person, try both options: s_i and t_i as nickname.
    // For each person, check if at least one of s_i or t_i is not used as s_j or t_j for any j != i.

    for (int i = 0; i < N; ++i) {
        // Try s_i as nickname
        bool can_s = true;
        for (int j = 0; j < N; ++j) {
            if (i == j) continue;
            if (s[i] == s[j] || s[i] == t[j]) {
                can_s = false;
                break;
            }
        }
        // Try t_i as nickname
        bool can_t = true;
        for (int j = 0; j < N; ++j) {
            if (i == j) continue;
            if (t[i] == s[j] || t[i] == t[j]) {
                can_t = false;
                break;
            }
        }
        if (!can_s && !can_t) {
            cout << "No" << endl;
            return 0;
        }
    }
    cout << "Yes" << endl;
    return 0;
}
