#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

const int SZ = 1 << 22;
const ull EMPTY = UINT64_MAX;

ull key[SZ];
unsigned char par[SZ];

ull hash64(ull x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    for (int i = 0; i < SZ; i++) {
        key[i] = EMPTY;
        par[i] = 0;
    }
    for (int i = 0; i < n; i++) {
        ull x;
        scanf("%llu", &x);
        ull h = hash64(x) & (SZ - 1);
        while (true) {
            if (par[h] == 0) {
                key[h] = x;
                par[h] = 1;
                break;
            }
            if (key[h] == x) {
                par[h] ^= 1;
                break;
            }
            h = (h + 1) & (SZ - 1);
        }
    }
    vector<ull> ans;
    for (int i = 0; i < SZ; i++) {
        if (par[i] == 1) ans.push_back(key[i]);
    }
    sort(ans.begin(), ans.end());
    for (size_t i = 0; i < ans.size(); i++) {
        printf("%llu\n", ans[i]);
    }
    return 0;
}

// Time: O(n + k log k), Memory: O(SZ)
