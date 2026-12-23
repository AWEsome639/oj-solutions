#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N;
        scanf("%d", &N);
        vector<string> g(N);
        for (int i = 0; i < N; ++i) {
            char buf[2005];
            scanf("%s", buf);
            g[i] = buf;
        }
        int NN = N * N;
        vector<int> up(NN, 0), down(NN, 0);
        for (int i = 0; i < N; ++i) {
            const string &row = g[i];
            int base = i * N;
            for (int j = 0; j < N; ++j) {
                if (row[j] == '#') {
                    up[base + j] = (i > 0 ? up[base - N + j] : 0) + 1;
                }
            }
        }
        for (int i = N - 1; i >= 0; --i) {
            const string &row = g[i];
            int base = i * N;
            for (int j = 0; j < N; ++j) {
                if (row[j] == '#') {
                    down[base + j] = (i < N - 1 ? down[base + N + j] : 0) + 1;
                }
            }
        }
        int ans = 0;
        vector<int> R(N, 0);
        for (int i = 0; i < N; ++i) {
            const string &row = g[i];
            int base = i * N;
            int run = 0;
            for (int j = N - 1; j >= 0; --j) {
                if (row[j] == '#') ++run;
                else run = 0;
                R[j] = run;
            }
            int leftRun = 0;
            for (int j = 0; j < N; ++j) {
                if (row[j] == '#') {
                    ++leftRun;
                    int sz = min(min(up[base + j], down[base + j]), min(leftRun, R[j]));
                    if (sz > ans) ans = sz;
                } else {
                    leftRun = 0;
                }
            }
        }
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
