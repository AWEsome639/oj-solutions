#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <set>
using namespace std;

static const int MAXN = 400005;
int n, q;
char str[MAXN + 2];
int s[MAXN + 2];
int mn[4 * MAXN + 8];
int lz[4 * MAXN + 8];
set<int> openS, closeS;

void build(int node, int l, int r) {
    lz[node] = 0;
    if (l == r) { mn[node] = s[l]; return; }
    int mid = (l + r) >> 1;
    build(node << 1, l, mid);
    build(node << 1 | 1, mid + 1, r);
    mn[node] = mn[node << 1] < mn[node << 1 | 1] ? mn[node << 1] : mn[node << 1 | 1];
}

void push(int node) {
    if (lz[node]) {
        int v = lz[node];
        mn[node << 1] += v; lz[node << 1] += v;
        mn[node << 1 | 1] += v; lz[node << 1 | 1] += v;
        lz[node] = 0;
    }
}

void add(int node, int l, int r, int ql, int qr, int v) {
    if (ql > r || qr < l) return;
    if (ql <= l && r <= qr) { mn[node] += v; lz[node] += v; return; }
    push(node);
    int mid = (l + r) >> 1;
    add(node << 1, l, mid, ql, qr, v);
    add(node << 1 | 1, mid + 1, r, ql, qr, v);
    mn[node] = mn[node << 1] < mn[node << 1 | 1] ? mn[node << 1] : mn[node << 1 | 1];
}

int lastLess(int node, int l, int r, int qr) {
    if (l > qr) return -1;
    if (mn[node] >= 2) return -1;
    if (l == r) return l;
    push(node);
    int mid = (l + r) >> 1;
    int res = lastLess(node << 1 | 1, mid + 1, r, qr);
    if (res != -1) return res;
    return lastLess(node << 1, l, mid, qr);
}

static char ibuf[1 << 22];
static int ilen = 0, ipos = 0;
static inline int rdInt() {
    for (;;) {
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return -1; }
        if (ibuf[ipos] > ' ' && ibuf[ipos] != '-') { }
        if ((ibuf[ipos] >= '0' && ibuf[ipos] <= '9')) break;
        ipos++;
    }
    int v = 0;
    for (;;) {
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) break; }
        char c = ibuf[ipos];
        if (c < '0' || c > '9') { ipos++; break; }
        v = v * 10 + (c - '0');
        ipos++;
    }
    return v;
}

int main() {
    n = rdInt(); q = rdInt();
    if (n < 0) return 0;
    for (int i = 1; i <= n; i++) {
        while (ipos < ilen && (ibuf[ipos] <= ' ')) ipos++;
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; }
        str[i] = ibuf[ipos++];
    }
    str[n + 1] = 0;
    s[0] = 0;
    for (int i = 1; i <= n; i++) {
        s[i] = s[i - 1] + (str[i] == '(' ? 1 : -1);
        if (str[i] == '(') openS.insert(i); else closeS.insert(i);
    }
    build(1, 1, n);
    for (int qi = 0; qi < q; qi++) {
        int x;
        x = rdInt();
        if (x < 0) break;
        int y;
        int isOpen = (str[x] == '(');
        if (isOpen) {
            y = x;
            if (!closeS.empty()) {
                int c = *closeS.begin();
                if (c < x) y = c;
            }
            if (y != x) {
                add(1, 1, n, y, x - 1, 2);
                str[x] = ')'; str[y] = '(';
                openS.erase(x); closeS.insert(x);
                closeS.erase(y); openS.insert(y);
            }
        } else {
            int lb = lastLess(1, 1, n, x - 1);
            int y0 = (lb == -1) ? 1 : lb + 1;
            y = x;
            set<int>::iterator it = openS.lower_bound(y0);
            if (it != openS.end() && *it <= x - 1) y = *it;
            if (y != x) {
                add(1, 1, n, y, x - 1, -2);
                str[x] = '('; str[y] = ')';
                closeS.erase(x); openS.insert(x);
                openS.erase(y); closeS.insert(y);
            }
        }
        printf("%d\n", y);
    }
    return 0;
}
