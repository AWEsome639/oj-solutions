#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) scanf("%d", &a[i]);
    const int OFFV = 100000, OFF2 = 200000;
    vector<unsigned char> seen(200001, 0), pairOk(400001, 0);
    vector<int> vals;
    vals.reserve(N);
    int goodCount = 0;
    for (int i = 0; i < N; ++i) {
        int v = a[i];
        bool good = false;
        if (!vals.empty()) {
            for (int x : vals) {
                int need = v - x;
                if (need >= -200000 && need <= 200000 && pairOk[need + OFF2]) {
                    good = true; break;
                }
            }
        }
        if (good) ++goodCount;
        if (!seen[v + OFFV]) {
            seen[v + OFFV] = 1;
            for (int x : vals) {
                int s = v + x;
                pairOk[s + OFF2] = 1;
            }
            pairOk[2 * v + OFF2] = 1;
            vals.push_back(v);
        }
    }
    printf("%d\n", goodCount);
    return 0;
}
