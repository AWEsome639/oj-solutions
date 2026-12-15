#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 500005;
static int n, q;
static int c1[MAXN], c2[MAXN], c3[MAXN];
static int fa[MAXN], ch0[MAXN], ch1[MAXN];
static signed char val[MAXN], tagv[MAXN];
static unsigned char maskv[MAXN];
static int stk[MAXN];
static unsigned char leafVal[2000005];
static int leafPar[2000005];
static int ord[MAXN];
static int cnt1[MAXN];
static unsigned char outv[MAXN];

static inline bool isRoot(int x){
    int f = fa[x];
    return ch0[f] != x && ch1[f] != x;
}
static inline void applyTag(int x, int v){
    if(!x) return;
    val[x] = v;
    maskv[x] = 1 << v;
    tagv[x] = v;
}
static inline void pushdown(int x){
    int t = tagv[x];
    if(t != -1){
        applyTag(ch0[x], t);
        applyTag(ch1[x], t);
        tagv[x] = -1;
    }
}
static inline void pushup(int x){
    maskv[x] = (1 << val[x]) | maskv[ch0[x]] | maskv[ch1[x]];
}
static void rotate(int x){
    int y = fa[x], z = fa[y];
    int k = (ch1[y] == x);
    if(!isRoot(y)){
        if(ch0[z] == y) ch0[z] = x; else ch1[z] = x;
    }
    fa[x] = z;
    int b = k ? ch0[x] : ch1[x];
    if(k){
        ch0[x] = y;
        ch1[y] = b;
    } else {
        ch1[x] = y;
        ch0[y] = b;
    }
    if(b) fa[b] = y;
    fa[y] = x;
    pushup(y);
    pushup(x);
}
static void splay(int x){
    int top = 0;
    int y = x;
    stk[top++] = y;
    while(!isRoot(y)){
        y = fa[y];
        stk[top++] = y;
    }
    while(top) pushdown(stk[--top]);
    while(!isRoot(x)){
        int p = fa[x], g = fa[p];
        if(!isRoot(p)){
            if((ch1[p] == x) == (ch1[g] == p)) rotate(p);
            else rotate(x);
        }
        rotate(x);
    }
}
static void access(int x){
    int y = 0;
    for(int u = x; u; u = fa[u]){
        splay(u);
        ch1[u] = y;
        pushup(u);
        y = u;
    }
    splay(x);
}

int main(){
    struct FastScanner {
        enum { SZ = 1 << 20 };
        char buf[SZ];
        size_t ip = 0, ilen = 0;
        inline char getChar(){
            if(ip >= ilen){ ilen = fread(buf, 1, SZ, stdin); ip = 0; if(!ilen) return 0; }
            return buf[ip++];
        }
        inline int readInt(){
            char c;
            do { c = getChar(); } while(c <= ' ' && c);
            int x = 0;
            while(c >= '0' && c <= '9'){
                x = x * 10 + (c - '0');
                c = getChar();
            }
            return x;
        }
        inline int readBit(){
            char c;
            do { c = getChar(); } while(c != '0' && c != '1');
            return c - '0';
        }
    } fs_;
    #define readInt() fs_.readInt()
    #define readBit() fs_.readBit()
    n = readInt();
    int leaves = 2 * n + 1;
    for(int i = 1; i <= n; i++){
        c1[i] = readInt(); c2[i] = readInt(); c3[i] = readInt();
        int arr[3] = {c1[i], c2[i], c3[i]};
        for(int t = 0; t < 3; t++){
            int x = arr[t];
            if(x <= n){
                fa[x] = i;
            } else {
                leafPar[x - n] = i;
            }
        }
    }
    for(int i = 1; i <= leaves; i++) leafVal[i] = readBit();
    // postorder iterative
    int topo = 0;
    static int st2[MAXN];
    int sp = 0;
    st2[sp++] = 1;
    while(sp){
        int u = st2[--sp];
        ord[topo++] = u;
        if(c1[u] <= n) st2[sp++] = c1[u];
        if(c2[u] <= n) st2[sp++] = c2[u];
        if(c3[u] <= n) st2[sp++] = c3[u];
    }
    for(int i = topo - 1; i >= 0; i--){
        int u = ord[i];
        int c = 0;
        int arr[3] = {c1[u], c2[u], c3[u]};
        for(int t = 0; t < 3; t++){
            int v = arr[t];
            int vv = (v <= n) ? outv[v] : leafVal[v - n];
            c += vv;
        }
        cnt1[u] = c;
        outv[u] = (c >= 2);
    }
    for(int i = 1; i <= n; i++){
        ch0[i] = ch1[i] = 0;
        val[i] = cnt1[i];
        maskv[i] = 1 << val[i];
        tagv[i] = -1;
    }
    int rootOut = outv[1];
    q = readInt();
    // output buffer
    static char obuf[1<<20];
    size_t op = 0;
    auto writeOut = [&](int v){
        obuf[op++] = char('0' + v);
        obuf[op++] = '\n';
        if(op > (1<<20) - 8){ fwrite(obuf, 1, op, stdout); op = 0; }
    };
    for(int qi = 0; qi < q; qi++){
        int x = readInt();
        int k = x - n;
        int old = leafVal[k];
        leafVal[k] = 1 - old;
        int p = leafPar[k];
        access(p);
        int target, newTarget, delta;
        if(old == 0){ target = 1; newTarget = 2; delta = 1; }
        else { target = 2; newTarget = 1; delta = -1; }
        int bit = 1 << target;
        if(maskv[p] == bit){
            applyTag(p, newTarget);
            rootOut ^= 1;
        } else {
            // find rightmost node with value != target
            int cur = p;
            while(true){
                pushdown(cur);
                int r = ch1[cur];
                if(r && maskv[r] != bit){ cur = r; continue; }
                if(val[cur] != target) break;
                cur = ch0[cur];
            }
            int qq = cur;
            splay(qq);
            int r = ch1[qq];
            if(r) applyTag(r, newTarget);
            val[qq] += delta;
            pushup(qq);
        }
        writeOut(rootOut);
    }
    if(op) fwrite(obuf, 1, op, stdout);
    return 0;
}
