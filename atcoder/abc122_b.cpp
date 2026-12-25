#include <bits/stdc++.h>
// Simple solution for longest ACGT substring

using namespace std;

int main() {
    string S;
    cin >> S;
    int n = S.size();
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = i; j < n; ++j) {
            bool ok = true;
            for (int k = i; k <= j; ++k) {
                char c = S[k];
                if (c != 'A' && c != 'C' && c != 'G' && c != 'T') {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                ans = max(ans, j - i + 1);
            }
        }
    }
    cout << ans << endl;
    return 0;
}
