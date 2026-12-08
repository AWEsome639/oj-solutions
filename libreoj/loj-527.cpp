#include <cstdio>
#include <vector>
#include <algorithm>
#include <cstring>
using namespace std;
typedef unsigned long long ull;

int main(){
    int n, m;
    if(scanf("%d %d", &n, &m) != 2) return 0;
    int W = (m + 63) / 64;
    vector<vector<ull>> Hh(n, vector<ull>(W, 0)), VE(max(0, n-1), vector<ull>(W, 0));
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m - 1; j++){
            int x; scanf("%d", &x);
            if(x) Hh[i][j >> 6] |= 1ULL << (j & 63);
        }
    }
    for(int i = 0; i < n - 1; i++){
        for(int j = 0; j < m; j++){
            int x; scanf("%d", &x);
            if(x) VE[i][j >> 6] |= 1ULL << (j & 63);
        }
    }
    long long ans = 0;
    int maxs = min(n, m) - 1;
    vector<vector<ull>> hbit = Hh; // for s=1: bit j set if edge at j
    vector<vector<ull>> vbit = VE;
    // for s=1, hbit currently represents single edge; vbit single edge
    for(int s = 1; s <= maxs; s++){
        if(s > 1){
            int sh = s - 1;
            int wordShift = sh >> 6, bitShift = sh & 63;
            for(int i = 0; i < n; i++){
                for(int w = 0; w < W; w++){
                    ull v = 0;
                    int src = w + wordShift;
                    if(src < W){
                        v = Hh[i][src] >> bitShift;
                        if(bitShift && src + 1 < W) v |= Hh[i][src + 1] << (64 - bitShift);
                    }
                    hbit[i][w] &= v;
                }
            }
            for(int i = 0; i < n - 1; i++){
                int srcRow = i + s - 1;
                if(srcRow > n - 2){ for(int w = 0; w < W; w++) vbit[i][w] = 0; continue; }
                for(int w = 0; w < W; w++) vbit[i][w] &= VE[srcRow][w];
            }
        }
        for(int i = 0; i + s < n; i++){
            const vector<ull>& a = hbit[i];
            const vector<ull>& b = hbit[i + s];
            const vector<ull>& c = vbit[i];
            int wordShift = s >> 6, bitShift = s & 63;
            for(int w = 0; w < W; w++){
                ull right = 0;
                int src = w + wordShift;
                if(src < W){
                    right = c[src] >> bitShift;
                    if(bitShift && src + 1 < W) right |= c[src + 1] << (64 - bitShift);
                }
                ull t = a[w] & b[w] & c[w] & right;
                ans += __builtin_popcountll(t);
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}
