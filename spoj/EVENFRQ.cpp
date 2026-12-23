#include <bits/stdc++.h>
using namespace std;
static inline uint64_t splitmix64(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}
int main() {
    uint64_t seed1 = (uint64_t)chrono::steady_clock::now().time_since_epoch().count();
    seed1 ^= (uint64_t)(uintptr_t)&seed1;
    uint64_t seed2 = splitmix64(seed1 ^ 0x123456789abcdef0ULL);
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        int N, Q;
        scanf("%d %d", &N, &Q);
        vector<long long> A(N + 1);
        for (int i = 1; i <= N; ++i) scanf("%lld", &A[i]);
        vector<uint64_t> p1(N + 1, 0), p2(N + 1, 0);
        auto rebuild = [&]() {
            for (int i = 1; i <= N; ++i) {
                uint64_t v = (uint64_t)A[i];
                p1[i] = p1[i - 1] ^ splitmix64(v ^ seed1);
                p2[i] = p2[i - 1] ^ splitmix64(v ^ seed2);
            }
        };
        rebuild();
        bool dirty = false;
        out += "Case " + to_string(tc) + ":\n";
        for (int qi = 0; qi < Q; ++qi) {
            int type;
            scanf("%d", &type);
            if (type == 0) {
                int X;
                long long V;
                scanf("%d %lld", &X, &V);
                A[X] += V;
                dirty = true;
            } else if (type == 1) {
                int L, R;
                long long V;
                scanf("%d %d %lld", &L, &R, &V);
                for (int i = L; i <= R; ++i) A[i] = V;
                dirty = true;
            } else {
                int L, R;
                scanf("%d %d", &L, &R);
                if (dirty) { rebuild(); dirty = false; }
                bool ok = ((p1[R] ^ p1[L - 1]) == 0) && ((p2[R] ^ p2[L - 1]) == 0) && (((R - L + 1) & 1) == 0);
                out += ok ? "Yes\n" : "No\n";
            }
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
