#include <bits/stdc++.h>
using namespace std;

static char ibuf[1 << 16];
static int ilen = 0, ipos = 0;
static inline char gc(){
    if(ipos == ilen){ ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if(ilen <= 0) return 0; }
    return ibuf[ipos++];
}
static inline bool readInt(int &out){
    char c = gc();
    while(c && (c < '0' || c > '9')) c = gc();
    if(!c) return false;
    int x = 0;
    while(c >= '0' && c <= '9'){ x = x * 10 + (c - '0'); c = gc(); }
    out = x;
    return true;
}

int main(){
    int N, M;
    if(!readInt(N)) return 0;
    readInt(M);
    vector<int> last(N + 2, -1);
    int ans = M;
    for(int i = 0; i < N; i++){
        int v = 0;
        readInt(v);
        if(v <= M){
            if(i - last[v] >= M + 1 && v < ans) ans = v;
            last[v] = i;
        }
    }
    for(int v = 0; v <= M; v++){
        if(N - last[v] >= M + 1 && v < ans) ans = v;
    }
    printf("%d\n", ans);
    return 0;
}
