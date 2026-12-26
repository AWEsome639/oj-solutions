#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<int> lg(100005, 0);
    for (int i = 2; i <= 100000; i++) lg[i] = lg[i >> 1] + 1;
    string out;
    for (int tc = 1; tc <= T; tc++) {
        int N, Q;
        scanf("%d %d", &N, &Q);
        vector<int> a(N);
        for (int i = 0; i < N; i++) scanf("%d", &a[i]);
        int K = lg[N] + 1;
        vector<vector<int> > st(K, vector<int>(N));
        st[0] = a;
        for (int k = 1; k < K; k++) {
            int len = 1 << k;
            int half = len >> 1;
            for (int i = 0; i + len <= N; i++)
                st[k][i] = min(st[k - 1][i], st[k - 1][i + half]);
        }
        out += "Scenario #";
        out += to_string(tc);
        out += ":\n";
        for (int qi = 0; qi < Q; qi++) {
            int A, B;
            scanf("%d %d", &A, &B);
            int l = A - 1, r = B - 1;
            int len = r - l + 1;
            int k = lg[len];
            int ans = min(st[k][l], st[k][r - (1 << k) + 1]);
            out += to_string(ans);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
