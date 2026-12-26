#include <bits/stdc++.h>
using namespace std;

// ABC385 C: chosen buildings must share the same height and form an arithmetic
// progression of indices with common difference d>=1. For each d, scan indices
// i=0..N-1; chain[i] = length of the longest same-height run ending at i along
// the residue class modulo d: chain[i]=chain[i-d]+1 if H[i]==H[i-d], else 1.
// Maximum over all d and i is the answer (a single building gives 1).
// O(N^2) simple operations (<=9e6 for N=3000), O(N) memory.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> H(N);
    for (int i = 0; i < N; ++i) cin >> H[i];
    int ans = 1;
    vector<int> chain(N);
    for (int d = 1; d < N; ++d) {
        for (int i = 0; i < N; ++i) {
            if (i >= d && H[i] == H[i - d]) chain[i] = chain[i - d] + 1;
            else chain[i] = 1;
            if (chain[i] > ans) ans = chain[i];
        }
    }
    cout << ans << '\n';
    return 0;
}
