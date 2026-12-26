#include <bits/stdc++.h>
using namespace std;

// ABC299 C: a level-L dango is either '-' followed by L copies of 'o',
// or L copies of 'o' followed by '-'. Therefore a maximal consecutive run
// of 'o' of length L forms a level-L dango iff a '-' is immediately before
// or immediately after the run. Scan all maximal 'o' runs in O(N).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string S;
    cin >> N >> S;
    int ans = -1;
    int i = 0;
    while (i < N) {
        if (S[i] == '-') { ++i; continue; }
        int j = i;
        while (j < N && S[j] == 'o') ++j;
        int len = j - i;
        bool leftDash = (i > 0 && S[i - 1] == '-');
        bool rightDash = (j < N && S[j] == '-');
        if (leftDash || rightDash) ans = max(ans, len);
        i = j;
    }
    cout << ans << '\n';
    return 0;
}
