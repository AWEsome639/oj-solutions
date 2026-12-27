#include <bits/stdc++.h>
using namespace std;

// Check if a number is a palindrome in decimal
bool is_palindrome(int x) {
    string s = to_string(x);
    int n = s.size();
    for(int i=0; i<n/2; ++i)
        if(s[i] != s[n-1-i]) return false;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Precompute palindromic numbers in [1,1000]
    vector<bool> pal(1001, false);
    for(int i=1; i<=1000; ++i) {
        pal[i] = is_palindrome(i);
    }

    int T;
    cin >> T;
    while(T--) {
        int A, B, L;
        cin >> A >> B >> L;

        // Build prefix sum of palindromic numbers in [A,B]
        vector<int> pre(B-A+2, 0); // pre[i]: number of palindromes in [A, A+i-1]
        for(int i=1; i<=B-A+1; ++i) {
            pre[i] = pre[i-1] + (pal[A+i-1] ? 1 : 0);
        }

        int max_cnt = 0, min_len = INT_MAX, best_S = -1, best_E = -1;
        for(int S = A; S <= B; ++S) {
            int max_E = min(B, S+L-1);
            for(int E = S; E <= max_E; ++E) {
                int cnt = pre[E-A+1] - pre[S-A];
                int len = E-S+1;
                if(cnt > max_cnt ||
                   (cnt == max_cnt && len < min_len) ||
                   (cnt == max_cnt && len == min_len && S < best_S)) {
                    max_cnt = cnt;
                    min_len = len;
                    best_S = S;
                    best_E = E;
                }
            }
        }
        if(max_cnt == 0) {
            cout << "Barren Land." << '\n';
        } else {
            cout << best_S << ' ' << best_E << '\n';
        }
    }
    return 0;
}
