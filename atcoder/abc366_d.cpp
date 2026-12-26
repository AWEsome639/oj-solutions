#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    int S = N + 1;
    vector<long long> P((size_t)S * S * S, 0);
    auto id = [S](int x, int y, int z) -> size_t {
        return ((size_t)x * S + y) * S + z;
    };
    for (int x = 1; x <= N; ++x) {
        for (int y = 1; y <= N; ++y) {
            for (int z = 1; z <= N; ++z) {
                long long a;
                scanf("%lld", &a);
                P[id(x, y, z)] = a + P[id(x - 1, y, z)] + P[id(x, y - 1, z)] + P[id(x, y, z - 1)]
                               - P[id(x - 1, y - 1, z)] - P[id(x - 1, y, z - 1)]
                               - P[id(x, y - 1, z - 1)] + P[id(x - 1, y - 1, z - 1)];
            }
        }
    }
    int Q;
    scanf("%d", &Q);
    while (Q--) {
        int Lx, Rx, Ly, Ry, Lz, Rz;
        scanf("%d %d %d %d %d %d", &Lx, &Rx, &Ly, &Ry, &Lz, &Rz);
        long long ans = P[id(Rx, Ry, Rz)]
                      - P[id(Lx - 1, Ry, Rz)] - P[id(Rx, Ly - 1, Rz)] - P[id(Rx, Ry, Lz - 1)]
                      + P[id(Lx - 1, Ly - 1, Rz)] + P[id(Lx - 1, Ry, Lz - 1)] + P[id(Rx, Ly - 1, Lz - 1)]
                      - P[id(Lx - 1, Ly - 1, Lz - 1)];
        printf("%lld\n", ans);
    }
    return 0;
}
