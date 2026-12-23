#include <bits/stdc++.h>
using namespace std;

// For each test case, check if we can remove all "100" substrings to make S empty
// We use a stack to simulate the process efficiently

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int case_num = 1; case_num <= T; ++case_num) {
        string S;
        cin >> S;
        vector<char> stk;
        for (char c : S) {
            stk.push_back(c);
            int n = stk.size();
            // Check if the last three characters are '1','0','0'
            if (n >= 3 && stk[n-3] == '1' && stk[n-2] == '0' && stk[n-1] == '0') {
                // Remove "100"
                stk.pop_back();
                stk.pop_back();
                stk.pop_back();
            }
        }
        cout << "Case " << case_num << ": " << (stk.empty() ? "yes" : "no") << '\n';
    }
    return 0;
}
