#include <bits/stdc++.h>
using namespace std;

int N;
vector<string> target;
vector<vector<int>> pref;
int dp[512][512][10]; // dp[r][c][k] for square size 2^k
int bestW[512][512][10], bestB[512][512][10];

int getOnes(int r, int c, int s) {
    int r2 = r + s - 1, c2 = c + s - 1;
    return pref[r2+1][c2+1] - pref[r][c2+1] - pref[r2+1][c] + pref[r][c];
}

int solve(int r, int c, int k) {
    int s = 1 << k;
    if (k == 0) {
        dp[r][c][k] = 0;
        return 0;
    }
    int h = s / 2;
    int qr[4] = {r, r, r+h, r+h};
    int qc[4] = {c, c+h, c, c+h};
    int ones[4], zeros[4], sub[4];
    for (int q = 0; q < 4; q++) {
        ones[q] = getOnes(qr[q], qc[q], h);
        zeros[q] = h*h - ones[q];
        sub[q] = solve(qr[q], qc[q], k-1);
    }
    int best = INT_MAX;
    int bw = -1, bb = -1;
    for (int w = 0; w < 4; w++) {
        for (int b = 0; b < 4; b++) {
            if (w == b) continue;
            int cost = ones[w] + zeros[b];
            for (int q = 0; q < 4; q++) {
                if (q != w && q != b) cost += sub[q];
            }
            if (cost < best) {
                best = cost;
                bw = w; bb = b;
            }
        }
    }
    dp[r][c][k] = best;
    bestW[r][c][k] = bw;
    bestB[r][c][k] = bb;
    return best;
}

void build(int r, int c, int k, vector<string>& out) {
    int s = 1 << k;
    if (k == 0) {
        out[r][c] = target[r][c];
        return;
    }
    int h = s / 2;
    int w = bestW[r][c][k];
    int b = bestB[r][c][k];
    int qr[4] = {r, r, r+h, r+h};
    int qc[4] = {c, c+h, c, c+h};
    for (int q = 0; q < 4; q++) {
        if (q == w) {
            for (int i = qr[q]; i < qr[q]+h; i++)
                for (int j = qc[q]; j < qc[q]+h; j++)
                    out[i][j] = '0';
        } else if (q == b) {
            for (int i = qr[q]; i < qr[q]+h; i++)
                for (int j = qc[q]; j < qc[q]+h; j++)
                    out[i][j] = '1';
        } else {
            build(qr[q], qc[q], k-1, out);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N;
    target.resize(N);
    for (int i = 0; i < N; i++) cin >> target[i];
    pref.assign(N+1, vector<int>(N+1, 0));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            pref[i+1][j+1] = pref[i][j+1] + pref[i+1][j] - pref[i][j] + (target[i][j] == '1');
        }
    }
    int k = 0;
    while ((1 << k) < N) k++;
    int ans = solve(0, 0, k);
    vector<string> out(N, string(N, '0'));
    build(0, 0, k, out);
    cout << ans << "\n";
    for (int i = 0; i < N; i++) cout << out[i] << "\n";
    return 0;
}
