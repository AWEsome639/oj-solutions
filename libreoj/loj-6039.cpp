#include <bits/stdc++.h>
// 6039: grouped knapsack. Items with the same cost c: only the most valuable
// ones can ever be chosen, so sort values descending and take prefix sums w[k].
// Transition: ndp[t] = max_k old[t-k*c] + w[k]. The prefix array is concave,
// so the optimal k is monotone in t; optimize each residue class with
// divide-and-conquer (decision monotonicity).
using namespace std;

int K;
vector<long long> olddp, ndp;
vector<long long> w;
int c, mmax;

void solve(int ql, int qr, int optL, int optR, const vector<int>& idx) {
    if (ql > qr) return;
    int qm = (ql + qr) / 2;
    int cap = idx[qm];
    long long best = -1;
    int bestK = optL;
    int hi = min(optR, min(qm, mmax));
    for (int k = optL; k <= hi; k++) {
        long long val = olddp[cap - k * c] + w[k];
        if (val > best) { best = val; bestK = k; }
    }
    ndp[cap] = max(ndp[cap], best);
    solve(ql, qm - 1, optL, bestK, idx);
    solve(qm + 1, qr, bestK, optR, idx);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N >> K;

    vector<vector<long long>> vals(301);
    for (int i = 0; i < N; i++) {
        int ci; long long vi;
        cin >> ci >> vi;
        vals[ci].push_back(vi);
    }

    olddp.assign(K + 1, 0);

    for (c = 1; c <= 300; c++) {
        if (vals[c].empty()) continue;
        sort(vals[c].begin(), vals[c].end(), greater<long long>());
        int keep = min((int)vals[c].size(), K / c);
        w.assign(keep + 1, 0);
        for (int k = 1; k <= keep; k++) w[k] = w[k - 1] + vals[c][k - 1];
        mmax = keep;

        ndp = olddp; // option: take nothing from this group
        for (int r = 0; r < c; r++) {
            vector<int> idx;
            for (int cap = r; cap <= K; cap += c) idx.push_back(cap);
            if (idx.empty()) continue;
            solve(0, (int)idx.size() - 1, 0, mmax, idx);
        }
        olddp.swap(ndp);
    }

    for (int i = 1; i <= K; i++) {
        cout << olddp[i] << (i == K ? '\n' : ' ');
    }
    return 0;
}
