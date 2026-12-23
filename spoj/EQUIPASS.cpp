#include <bits/stdc++.h>
using namespace std;
static unsigned char typed[6 * 100000 + 10];
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        int N;
        scanf("%d", &N);
        int typedCount = 0;
        vector<int> touched;
        touched.reserve(N);
        for (int i = 0; i < N; ++i) {
            char buf[16];
            scanf("%s", buf);
            int L = (int)strlen(buf);
            int d[6];
            int val = 0;
            for (int j = 0; j < L; ++j) { d[j] = buf[j] - '0'; val = val * 10 + d[j]; }
            int base = L * 100000;
            bool found = typed[base + val] != 0;
            if (!found) {
                for (int k = 1; k <= 9 && !found; ++k) {
                    int cur[32], nxt[32];
                    int sz = 1;
                    cur[0] = 0;
                    bool possible = true;
                    for (int pos = 0; pos < L; ++pos) {
                        int a = d[pos] + k, b = d[pos] - k;
                        bool va = (a <= 9), vb = (b >= 0);
                        if (!va && !vb) { possible = false; break; }
                        int nsz = 0;
                        for (int t = 0; t < sz; ++t) {
                            if (va) nxt[nsz++] = cur[t] * 10 + a;
                            if (vb) nxt[nsz++] = cur[t] * 10 + b;
                        }
                        for (int t = 0; t < nsz; ++t) cur[t] = nxt[t];
                        sz = nsz;
                    }
                    if (!possible) continue;
                    for (int t = 0; t < sz; ++t) {
                        if (typed[base + cur[t]]) { found = true; break; }
                    }
                }
            }
            if (!found) {
                ++typedCount;
                int key = base + val;
                if (!typed[key]) { typed[key] = 1; touched.push_back(key); }
            }
        }
        out += "Case " + to_string(tc) + ": " + to_string(typedCount) + "\n";
        for (int key : touched) typed[key] = 0;
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
