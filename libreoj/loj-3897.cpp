#include <bits/stdc++.h>
using namespace std;

const int MAXM = 2000005;
const int MAXANS = 4000100;
const int MAXPQ = 6000500;

int a[MAXM];
int p[1005], b[1005], cnt[1005];

vector<int> qv[1005];
int hd[1005];

int ansx[MAXANS], ansy[MAXANS];
int ansn = 0;

int pqarr[MAXPQ];
int qh = 0, qt = 0;

int pos = 1, sz = 0;

inline bool qempty(int x) { return hd[x] == (int)qv[x].size(); }
inline int qback(int x) { return qv[x].back(); }
inline int qfront(int x) { return qv[x][hd[x]]; }
inline int qsize(int x) { return (int)qv[x].size() - hd[x]; }
inline void qpush(int x, int v) { qv[x].push_back(v); }
inline void qpop_back(int x) {
    qv[x].pop_back();
    if (hd[x] == (int)qv[x].size()) { qv[x].clear(); hd[x] = 0; }
}
inline void qpop_front(int x) {
    hd[x]++;
    if (hd[x] == (int)qv[x].size()) { qv[x].clear(); hd[x] = 0; }
}

inline void change(int x, int y) {
    ansx[ansn] = x;
    ansy[ansn] = y;
    ansn++;
    if (y == 0) {
        pqarr[qt++] = x;
        if (!qempty(x) && qback(x) == a[pos]) {
            qpop_back(x);
            cnt[a[pos]]--;
            if (cnt[a[pos]] == 0) {
                sz--;
                p[a[pos]] = 0;
            }
            if (qempty(x)) b[a[pos]] = 0;
        } else {
            qpush(x, a[pos]);
            if (cnt[a[pos]] == 0) {
                sz++;
                p[a[pos]] = x;
            }
            cnt[a[pos]]++;
            if (qsize(x) == 1) b[a[pos]] = 1;
        }
        pos++;
    } else {
        pqarr[qt++] = x;
        pqarr[qt++] = y;
        if (qfront(x) == qfront(y)) {
            int c = qfront(x);
            b[c] = 0;
            cnt[c] -= 2;
            if (cnt[c] == 0) {
                sz--;
                p[c] = 0;
                b[c] = 0;
            }
            qpop_front(x);
            qpop_front(y);
            if (!qempty(x)) b[qfront(x)] = 1;
            if (!qempty(y)) b[qfront(y)] = 1;
        }
    }
}

static char inbuf[1 << 20];
static int inpos = 0, inlen = 0;

inline int readint() {
    int c;
    for (;;) {
        if (inpos >= inlen) {
            inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
            inpos = 0;
            if (inlen <= 0) return 0;
        }
        c = inbuf[inpos];
        if (c > ' ') break;
        inpos++;
    }
    int x = 0;
    for (;;) {
        x = x * 10 + (c - '0');
        inpos++;
        if (inpos >= inlen) {
            inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
            inpos = 0;
            if (inlen <= 0) break;
        }
        c = inbuf[inpos];
        if (c <= ' ') { inpos++; break; }
    }
    return x;
}

static char outbuf[1 << 20];
static int outpos = 0;

inline void flushout() {
    if (outpos > 0) {
        fwrite(outbuf, 1, outpos, stdout);
        outpos = 0;
    }
}
inline void putch(char c) {
    if (outpos == (int)sizeof(outbuf)) flushout();
    outbuf[outpos++] = c;
}
inline void putint(int x) {
    if (x == 0) { putch('0'); return; }
    char tmp[12];
    int l = 0;
    while (x > 0) { tmp[l++] = char('0' + x % 10); x /= 10; }
    while (l > 0) putch(tmp[--l]);
}

int main() {
    FILE *fi = fopen("meow.in", "r");
    if (fi) {
        fclose(fi);
        freopen("meow.in", "r", stdin);
        freopen("meow.out", "w", stdout);
    }

    int T = readint();
    while (T--) {
        pos = 1;
        sz = 0;
        memset(p, 0, sizeof(p));
        memset(b, 0, sizeof(b));
        memset(cnt, 0, sizeof(cnt));
        ansn = 0;
        int n = readint(), m = readint(), k = readint();
        int sp = n;
        qh = qt = 0;
        for (int x = 1; x <= n; x++) { qv[x].clear(); hd[x] = 0; }
        for (int i = 1; i <= n; i++) {
            if (i != sp) pqarr[qt++] = i;
        }
        vector<int> ap(k + 5, 0);
        for (int i = 1; i <= m; i++) {
            a[i] = readint();
            a[i + 1] = 0;
        }
        for (int i = 1; i <= m; i++) {
            if (sz == 2 * (n - 1) && !cnt[a[i]]) {
                int ti = i;
                for (int j = i + 1; j <= m; j++) {
                    if (a[j] == a[i]) {
                        for (int w = i + 1; w <= j; w++) ap[a[w]] = p[a[w]];
                        change(sp, 0);
                        for (int w = i + 1; w <= j; w++) {
                            if (a[w] == a[i]) change(sp, 0);
                            else change(ap[a[w]], 0);
                        }
                        i = j;
                        break;
                    }
                    if (b[a[j]]) {
                        int topc = qback(p[a[j]]);
                        if (ap[topc]) {
                            for (int w = i + 1; w <= j; w++) ap[a[w]] = p[a[w]];
                            change(sp, 0);
                            sp = p[a[j]];
                            for (int w = i + 1; w <= j; w++) change(ap[a[w]], 0);
                        } else {
                            for (int w = i + 1; w <= j; w++) ap[a[w]] = p[a[w]];
                            change(p[a[j]], 0);
                            for (int w = i + 1; w < j; w++) change(ap[a[w]], 0);
                            change(sp, 0);
                            change(sp, p[a[j]]);
                        }
                        i = j;
                        break;
                    } else {
                        ap[a[j]] ^= 1;
                    }
                }
                for (int j = ti; j <= i; j++) ap[a[j]] = 0;
                continue;
            }
            if (p[a[i]]) {
                if (qback(p[a[i]]) == a[i]) {
                    change(p[a[i]], 0);
                } else {
                    change(sp, 0);
                    change(sp, p[a[i]]);
                }
            } else {
                while (qh < qt && (pqarr[qh] == sp || qsize(pqarr[qh]) >= 2)) {
                    qh++;
                }
                change(pqarr[qh], 0);
            }
        }
        putint(ansn);
        putch('\n');
        for (int it = 0; it < ansn; it++) {
            if (ansy[it] == 0) {
                putch('1'); putch(' ');
                putint(ansx[it]); putch('\n');
            } else {
                putch('2'); putch(' ');
                putint(ansx[it]); putch(' ');
                putint(ansy[it]); putch('\n');
            }
        }
        flushout();
    }
    flushout();
    return 0;
}
