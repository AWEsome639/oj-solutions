#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int X, N;
    cin >> X >> N;
    set<int> forbidden;
    for (int i = 0; i < N; ++i) {
        int p;
        cin >> p;
        forbidden.insert(p);
    }
    int ans = X;
    int min_diff = INT_MAX;
    // Try all possible candidates in increasing order of |i - X|, and for tie, smaller i
    for (int d = 0; d <= 101; ++d) {
        // First try X - d
        int cand1 = X - d;
        if (forbidden.count(cand1) == 0) {
            ans = cand1;
            break;
        }
        // Then try X + d (if d != 0)
        if (d != 0) {
            int cand2 = X + d;
            if (forbidden.count(cand2) == 0) {
                ans = cand2;
                break;
            }
        }
    }
    cout << ans << endl;
    return 0;
}
