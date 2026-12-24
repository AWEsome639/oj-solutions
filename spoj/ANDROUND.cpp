#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    vector<int> A;
    vector<int> pref;
    while (T--) {
        int N; long long K;
        scanf("%d %lld", &N, &K);
        A.resize(N);
        for (int i = 0; i < N; ++i) scanf("%d", &A[i]);
        long long r = K;
        if (2 * r + 1 >= N) {
            int all = A[0];
            for (int i = 1; i < N; ++i) all &= A[i];
            for (int i = 0; i < N; ++i) {
                if (i) out.push_back(' ');
                out += to_string(all);
            }
            out.push_back('\n');
            continue;
        }
        int R = (int)r;
        int M = 3 * N;
        pref.assign(M + 1, 0);
        vector<int> ans(N, 0);
        for (int bit = 0; bit < 31; ++bit) {
            for (int j = 0; j < M; ++j) {
                int v = (A[j % N] >> bit) & 1;
                pref[j + 1] = pref[j] + (v == 0 ? 1 : 0);
            }
            int mask = 1 << bit;
            for (int i = 0; i < N; ++i) {
                int c = i + N;
                int l = c - R, rr = c + R;
                if (pref[rr + 1] - pref[l] == 0) ans[i] |= mask;
            }
        }
        for (int i = 0; i < N; ++i) {
            if (i) out.push_back(' ');
            out += to_string(ans[i]);
        }
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
