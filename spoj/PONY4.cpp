#include <cstdio>
#include <vector>
#include <algorithm>

typedef unsigned long long ull;
typedef __int128 lll;

static char rd[1 << 22];
static size_t rp = 0, rl = 0;

static bool nextToken(char *buf, int cap) {
    int c;
    for (;;) {
        if (rp == rl) { rl = fread(rd, 1, sizeof(rd), stdin); rp = 0; if (!rl) return false; }
        c = (unsigned char)rd[rp];
        if (c == ' ' || c == '\n' || c == '\r' || c == '\t') rp++;
        else break;
    }
    int n = 0;
    for (;;) {
        if (rp == rl) { rl = fread(rd, 1, sizeof(rd), stdin); rp = 0; if (!rl) break; }
        c = (unsigned char)rd[rp];
        if (c == ' ' || c == '\n' || c == '\r' || c == '\t') break;
        if (n < cap - 1) buf[n++] = (char)c;
        rp++;
    }
    buf[n] = 0;
    return true;
}

/* returns true when token is a pure number, parsed into v */
static bool asNumber(const char *s, ull &v) {
    if (!*s) return false;
    ull r = 0;
    for (const char *p = s; *p; p++) {
        if (*p < '0' || *p > '9') return false;
        r = r * 10 + (ull)(*p - '0');
    }
    v = r;
    return true;
}

static ull nextNum() {
    static char buf[64];
    ull v;
    while (nextToken(buf, 60)) if (asNumber(buf, v)) return v;
    return 0;
}

int main() {
    int T;
    {
        char b[64]; ull v;
        if (!nextToken(b, 60)) return 0;
        asNumber(b, v);
        T = (int)v;
    }
    static char ob[1 << 20];
    size_t oi = 0;
    for (int tc = 1; tc <= T; tc++) {
        ull N = nextNum(), M = nextNum(), K = nextNum();
        std::vector<ull> A((size_t)N);
        for (ull i = 0; i < N; i++) A[(size_t)i] = nextNum();

        ull lo = M + 1, hi = 1000000000000000000ULL, ans = hi;
        if (lo > hi) lo = hi;
        while (lo <= hi) {
            ull mid = lo + (hi - lo) / 2;
            lll s = 0;
            for (ull i = 0; i < N; i++) {
                s += (lll)(mid / A[(size_t)i]) - (lll)(M / A[(size_t)i]);
                if (s >= (lll)K) break;
            }
            if (s >= (lll)K) { ans = mid; hi = mid - 1; }
            else lo = mid + 1;
        }

        /* count strictly before ans */
        lll before = 0;
        for (ull i = 0; i < N; i++) before += (lll)((ans - 1) / A[(size_t)i]) - (lll)(M / A[(size_t)i]);
        lll r = (lll)K - before;                    /* which simultaneous hit at time ans */
        std::vector<std::pair<ull, int> > who;
        for (int i = 0; i < (int)N; i++) if (ans % A[(size_t)i] == 0) who.push_back(std::make_pair(A[(size_t)i], i));
        std::sort(who.begin(), who.end());
        int idx = who[(size_t)(r - 1)].second;

        const char *pfx = "Case #";
        for (const char *p = pfx; *p; p++) ob[oi++] = *p;
        char tmp[24]; int m = 0, v2 = tc;
        while (v2 > 0) { tmp[m++] = (char)('0' + v2 % 10); v2 /= 10; }
        while (m > 0) ob[oi++] = tmp[--m];
        ob[oi++] = ':'; ob[oi++] = ' ';
        int m2 = 0, v3 = idx;
        if (v3 == 0) tmp[m2++] = '0';
        while (v3 > 0) { tmp[m2++] = (char)('0' + v3 % 10); v3 /= 10; }
        while (m2 > 0) ob[oi++] = tmp[--m2];
        ob[oi++] = '\n';
    }
    fwrite(ob, 1, oi, stdout);
    return 0;
}
