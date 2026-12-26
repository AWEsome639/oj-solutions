#include <bits/stdc++.h>
using namespace std;

// ABC314 C: each position belongs to exactly one color, so the right circular
// shift by 1 for different colors touch disjoint index sets. Collect positions
// per color in increasing order; for positions p[0]<...<p[k-1], new[p[0]]=old[p[k-1]]
// and new[p[j]]=old[p[j-1]] for j>=1. In-place descending assignment works.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    string S;
    cin >> S;
    vector<vector<int>> pos(M + 1);
    for (int i = 0; i < N; ++i) {
        int c;
        cin >> c;
        pos[c].push_back(i);
    }
    for (int c = 1; c <= M; ++c) {
        const vector<int>& p = pos[c];
        int k = (int)p.size();
        if (k <= 1) continue;
        char last = S[p[k - 1]];
        for (int j = k - 1; j >= 1; --j) S[p[j]] = S[p[j - 1]];
        S[p[0]] = last;
    }
    cout << S << '\n';
    return 0;
}
