#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ABC345 C: distinct strings obtainable by exactly one swap i<j.
// - Swapping positions with different characters yields a string differing
//   from S exactly at i and j, so it uniquely determines the unordered pair;
//   such results number C(N,2) - sum_c C(freq[c],2).
// - Swapping two equal characters yields S itself. If any character occurs at
//   least twice (same>0), S is an additional distinct result; S can never be
//   produced by swapping unequal characters.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    ll N = (ll)S.size();
    vector<ll> f(26, 0);
    for (size_t i = 0; i < S.size(); ++i) f[S[i] - 'a']++;
    ll total = N * (N - 1) / 2;
    ll same = 0;
    for (int i = 0; i < 26; ++i) same += f[i] * (f[i] - 1) / 2;
    ll ans = total - same + (same > 0 ? 1 : 0);
    cout << ans << '\n';
    return 0;
}
