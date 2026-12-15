#include <bits/stdc++.h>
using namespace std;

static const int MAXV = 1000000;

static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;
static inline int readInt() {
    char c;
    while (true) {
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return 0; }
        c = ibuf[ipos++];
        if (c >= '0' && c <= '9') break;
    }
    int x = 0;
    while (true) {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) break; }
        c = ibuf[ipos];
        if (c < '0' || c > '9') { ipos++; break; }
        ipos++;
    }
    return x;
}

int main() {
    int m = readInt();
    vector<unsigned char> voucher(MAXV + 1, 0);
    for (int i = 0; i < m; i++) {
        int b = readInt();
        if (b >= 1 && b <= MAXV) voucher[b] = 1;
    }
    int n = readInt();
    vector<unsigned char> used(MAXV + 1, 0);
    vector<int> cur(MAXV + 1, 0); // next unchecked multiple for each a
    vector<long long> ans;
    ans.reserve(m);
    long long cust = 0; // total customers served so far (1-based when counting)
    for (int day = 0; day < n; day++) {
        int a = readInt();
        if (a < 1) a = 1;
        if (a > MAXV) {
            // every package bought is > MAXV, no voucher can be obtained
            cust += a;
            continue;
        }
        int pos = cur[a];
        if (pos == 0) pos = a;
        int need = a; // a customers this day; each buys smallest remaining multiple of a
        while (need > 0 && pos <= MAXV) {
            if (!used[pos]) {
                used[pos] = 1;
                cust++;
                need--;
                if (voucher[pos]) ans.push_back(cust);
            }
            pos += a;
        }
        cur[a] = pos; // all multiples below pos have been sold or examined
        cust += need; // remaining customers buy packages numbered > MAXV
    }
    string out;
    out.reserve(16 + ans.size() * 8);
    {
        char tmp[32];
        int len = snprintf(tmp, sizeof(tmp), "%d\n", (int)ans.size());
        out.append(tmp, len);
    }
    for (size_t i = 0; i < ans.size(); i++) {
        char tmp[32];
        int len = snprintf(tmp, sizeof(tmp), "%lld\n", ans[i]);
        out.append(tmp, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
