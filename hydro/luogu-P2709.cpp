#include <bits/stdc++.h>
using namespace std;

// Fast input reader
namespace FastIO {
    const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE];
    int bufPos = 0, bufLen = 0;

    inline char readChar() {
        if (bufPos == bufLen) {
            bufLen = (int)fread(buf, 1, BUFSIZE, stdin);
            bufPos = 0;
            if (bufLen == 0) return 0;
        }
        return buf[bufPos++];
    }

    inline bool readInt(int &out) {
        char c = readChar();
        while (c != 0 && (c < '0' || c > '9') && c != '-') c = readChar();
        if (c == 0) return false;
        bool neg = false;
        if (c == '-') { neg = true; c = readChar(); }
        int x = 0;
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = readChar(); }
        out = neg ? -x : x;
        return true;
    }
}

const int MAXN = 100005;

int n, m, k;
int a[MAXN];
int cnt[MAXN];
long long ans[MAXN];
int blockSize;

struct Query {
    int l, r, id;
};

bool cmpQuery(const Query &x, const Query &y) {
    int bx = x.l / blockSize, by = y.l / blockSize;
    if (bx != by) return bx < by;
    // odd-even ordering cuts pointer movement roughly in half
    if (bx & 1) return x.r > y.r;
    return x.r < y.r;
}

int main() {
    if (!FastIO::readInt(n)) return 0;
    FastIO::readInt(m);
    FastIO::readInt(k);
    for (int i = 1; i <= n; ++i) FastIO::readInt(a[i]);

    // block size around n / sqrt(m)
    blockSize = (int)(n / sqrt((double)m));
    if (blockSize < 1) blockSize = 1;

    static Query qs[MAXN];
    for (int i = 0; i < m; ++i) {
        FastIO::readInt(qs[i].l);
        FastIO::readInt(qs[i].r);
        qs[i].id = i;
    }
    sort(qs, qs + m, cmpQuery);

    int curL = 1, curR = 0;
    long long cur = 0;
    for (int i = 0; i < m; ++i) {
        int l = qs[i].l, r = qs[i].r;

        while (curR < r) {
            ++curR;
            int v = a[curR];
            cur += 2LL * cnt[v] + 1;
            ++cnt[v];
        }
        while (curR > r) {
            int v = a[curR];
            cur -= 2LL * cnt[v] - 1;
            --cnt[v];
            --curR;
        }
        while (curL < l) {
            int v = a[curL];
            cur -= 2LL * cnt[v] - 1;
            --cnt[v];
            ++curL;
        }
        while (curL > l) {
            --curL;
            int v = a[curL];
            cur += 2LL * cnt[v] + 1;
            ++cnt[v];
        }

        ans[qs[i].id] = cur;
    }

    // Buffered output
    string out;
    out.reserve((size_t)m * 8);
    char tmp[24];
    for (int i = 0; i < m; ++i) {
        long long x = ans[i];
        int len = 0;
        if (x == 0) tmp[len++] = '0';
        while (x > 0) { tmp[len++] = (char)('0' + (int)(x % 10)); x /= 10; }
        while (len > 0) out.push_back(tmp[--len]);
        out.push_back('\n');
    }
    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
