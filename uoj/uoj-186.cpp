// UOJ #186 【UR #13】Yist  --- standard IO, needs main()
#include <cstdio>
#include <cstring>

static int N, Q;
static int *A, *posv, *pL, *pR, *stk, *bit;
static char *maskbuf;

static char *ibuf; static size_t ipos, ilen;
static inline int rbyte(){
    if(ipos >= ilen){ ilen = fread(ibuf, 1, 1u<<20, stdin); ipos = 0; if(!ilen) return -1; }
    return (int)(unsigned char)ibuf[ipos++];
}
static inline int rint_(){
    int c = rbyte();
    while(c != -1 && (c < '0' || c > '9')) c = rbyte();
    int x = 0;
    while(c >= '0' && c <= '9'){ x = x*10 + (c - '0'); c = rbyte(); }
    return x;
}
static inline void rstr01(char *dst, int len){
    int c = rbyte();
    while(c != -1 && c != '0' && c != '1') c = rbyte();
    for(int i = 0; i < len; i++){ dst[i] = (char)c; c = rbyte(); }
}
static inline void bitAdd(int i, int d){ for(; i <= N; i += i & (-i)) bit[i] += d; }
static inline int bitSum(int i){ int s = 0; for(; i > 0; i -= i & (-i)) s += bit[i]; return s; }

int main(){
    ibuf = new char[1u<<20];
    N = rint_();
    A = new int[N+2]; posv = new int[N+2]; pL = new int[N+2]; pR = new int[N+2];
    stk = new int[N+2]; bit = new int[N+2]; maskbuf = new char[N+2];
    for(int i = 1; i <= N; i++){ A[i] = rint_(); posv[A[i]] = i; }
    Q = rint_();
    for(int qi = 0; qi < Q; qi++){
        rstr01(maskbuf, N);
        int k = 0;
        for(int i = 1; i <= N; i++) if(maskbuf[i-1] == '1') k++;
        // pL[p] = nearest q<p with mask[q] && A[q] < A[p]   (0 if none)
        int top = 0;
        for(int p = 1; p <= N; p++){
            int v = A[p];
            int lo = 0, hi = top;
            while(lo < hi){ int mid = (lo + hi) >> 1; if(A[stk[mid]] < v) lo = mid + 1; else hi = mid; }
            pL[p] = lo ? stk[lo-1] : 0;
            if(maskbuf[p-1] == '1'){
                while(top > 0 && A[stk[top-1]] > v) top--;
                stk[top++] = p;
            }
        }
        // pR[p] = nearest q>p with mask[q] && A[q] < A[p]  (N+1 if none)
        top = 0;
        for(int p = N; p >= 1; p--){
            int v = A[p];
            int lo = 0, hi = top;
            while(lo < hi){ int mid = (lo + hi) >> 1; if(A[stk[mid]] < v) lo = mid + 1; else hi = mid; }
            pR[p] = lo ? stk[lo-1] : (N+1);
            if(maskbuf[p-1] == '1'){
                while(top > 0 && A[stk[top-1]] > v) top--;
                stk[top++] = p;
            }
        }
        // Fenwick over all-present = 1
        for(int i = 1; i <= N; i++) bit[i] = i & (-i);
        int ans = N + 1;
        for(int v = 1; v <= N; v++){
            int p = posv[v];
            if(maskbuf[p-1] == '0'){
                int d = bitSum(pR[p] - 1) - bitSum(pL[p]);
                if(d < ans) ans = d;
                bitAdd(p, -1);
            }
        }
        if(k + 1 < ans) ans = k + 1;
        printf("%d\n", ans);
    }
    return 0;
}
