#include <bits/stdc++.h>
using namespace std;

// ABC329 C: for a character c, substrings c^1, c^2, ..., c^k are all obtainable
// iff some maximal run of c has length >= k. Thus the number of distinct such
// substrings is the maximum run length of c, and the answer is the sum over all
// 26 letters of their maximum run lengths. O(N).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string S;
    if (!(cin >> N >> S)) return 0;
    int mx[26] = {};
    int i = 0;
    while (i < N) {
        int j = i;
        while (j < N && S[j] == S[i]) ++j;
        mx[S[i] - 'a'] = max(mx[S[i] - 'a'], j - i);
        i = j;
    }
    long long ans = 0;
    for (int c = 0; c < 26; ++c) ans += mx[c];
    cout << ans << '\n';
    return 0;
}
