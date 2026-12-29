#include <bits/stdc++.h>
using namespace std;
typedef uint32_t u32; typedef uint64_t u64;
static const u32 MOD = 19901013;
static inline u32 ad(u32 a, u32 b){ a += b; if(a >= MOD) a -= MOD; return a; }
static inline u32 sb(u32 a, u32 b){ return a >= b ? a - b : a + MOD - b; }
static inline u32 ml(u32 a, u32 b){ return (u32)((u64)a * b % MOD); }

int n, m;
char g[16][17];
// G[r1][r2][c1][c2] = #matchings (monomers allowed) on rows r1..r2 x cols c1..c2
u32 G[16][16][16][16];
u32 bufA[1 << 15], bufB[1 << 15];
u32 ans = 0;

// inner IE over column cuts, segment weights W[c1][c2]
static void finish(const u32 W[16][16], int sign){
    u32 B[17];
    B[0] = 1;
    for(int j = 1; j <= m; j++){
        u32 s = 0;
        for(int i = 0; i < j; i++) s = sb(s, ml(B[i], W[i][j - 1]));
        B[j] = s;
    }
    u32 inner = sb(0, B[m]);
    ans = sign > 0 ? ad(ans, inner) : sb(ans, inner);
}

// enumerate row-cut sets S; W = product of g(band, seg) over finalized bands
static void rec(int i, int start, int sign, const u32 W[16][16]){
    if(i == n - 1){
        u32 L[16][16];
        for(int c1 = 0; c1 < m; c1++) for(int c2 = c1; c2 < m; c2++)
            L[c1][c2] = ml(W[c1][c2], G[start][i][c1][c2]);
        finish(L, sign);
        return;
    }
    rec(i + 1, start, sign, W); // no cut at boundary i
    u32 C[16][16];
    for(int c1 = 0; c1 < m; c1++) for(int c2 = c1; c2 < m; c2++)
        C[c1][c2] = ml(W[c1][c2], G[start][i][c1][c2]);
    rec(i + 1, i + 1, -sign, C); // cut: band start..i finalized
}

int main(){
    if(scanf("%d %d", &n, &m) != 2) return 0;
    for(int i = 0; i < n; i++) scanf("%s", g[i]);
    if(n > m){ // transpose so band height = min(n,m); problem is symmetric
        static char t[16][17];
        for(int i = 0; i < n; i++) for(int j = 0; j < m; j++) t[j][i] = g[i][j];
        for(int j = 0; j < m; j++){ t[j][n] = 0; memcpy(g[j], t[j], n + 1); }
        swap(n, m);
    }
    // all subrectangle matching counts: broken-profile DP, one run per (band, start col)
    for(int r1 = 0; r1 < n; r1++) for(int r2 = r1; r2 < n; r2++){
        int h = r2 - r1 + 1, S = 1 << h;
        for(int c1 = 0; c1 < m; c1++){
            u32 *cur = bufA, *nxt = bufB;
            memset(cur, 0, S * sizeof(u32));
            cur[0] = 1;
            for(int c = c1; c < m; c++){
                bool canH = (c + 1 < m);
                for(int r = 0; r < h; r++){
                    int rr = r1 + r;
                    bool obst = (g[rr][c] == 'x');
                    bool hok = canH && (g[rr][c + 1] != 'x');
                    bool vok = (r + 1 < h) && (g[rr + 1][c] != 'x');
                    u32 *A = cur, *B = nxt;
                    memset(B, 0, S * sizeof(u32));
                    int b = 1 << r, b2 = 1 << (r + 1);
                    if(obst){
                        for(int s = 0; s < S; s++){
                            u32 v = A[s];
                            if(v && !(s & b)) B[s] = v;
                        }
                    } else {
                        for(int s = 0; s < S; s++){
                            u32 v = A[s];
                            if(!v) continue;
                            if(s & b){
                                u32 &t = B[s ^ b]; t = ad(t, v);
                            } else {
                                u32 &t0 = B[s]; t0 = ad(t0, v);
                                if(hok){ u32 &t1 = B[s | b]; t1 = ad(t1, v); }
                                if(vok && !(s & b2)){ u32 &t2 = B[s | b2]; t2 = ad(t2, v); }
                            }
                        }
                    }
                    u32 *tmp = cur; cur = nxt; nxt = tmp;
                }
                G[r1][r2][c1][c] = cur[0];
            }
        }
    }
    u32 W0[16][16];
    for(int c1 = 0; c1 < m; c1++) for(int c2 = c1; c2 < m; c2++) W0[c1][c2] = 1;
    rec(0, 0, 1, W0);
    printf("%u\n", ans);
    return 0;
}
