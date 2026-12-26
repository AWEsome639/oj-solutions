#include <bits/stdc++.h>
using namespace std;

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;
static void skipWs() {
    while (true) {
        if (ipos >= ilen) {
            ilen = (int)fread(ibuf, 1, BUFSIZE, stdin);
            ipos = 0;
            if (ilen == 0) return;
        }
        if (ibuf[ipos] > ' ') return;
        ipos++;
    }
}
static char readOp() {
    skipWs();
    if (ipos >= ilen) return 0;
    return ibuf[ipos++];
}
static long long readLong() {
    skipWs();
    if (ipos >= ilen) return 0;
    int sign = 1;
    if (ibuf[ipos] == '-') { sign = -1; ipos++; }
    long long x = 0;
    while (true) {
        if (ipos >= ilen) {
            ilen = (int)fread(ibuf, 1, BUFSIZE, stdin);
            ipos = 0;
            if (ilen == 0) break;
        }
        char c = ibuf[ipos];
        if (c < '0' || c > '9') break;
        x = x * 10 + (c - '0');
        ipos++;
    }
    return x * sign;
}

int main() {
    int Q = (int)readLong();
    if (Q <= 0) return 0;
    vector<char> ops(Q);
    vector<long long> params(Q);
    vector<long long> vals;
    vals.reserve(Q);
    for (int i = 0; i < Q; i++) {
        char c = readOp();
        long long v = readLong();
        ops[i] = c;
        params[i] = v;
        if (c == 'I') vals.push_back(v);
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = (int)vals.size();
    vector<int> bit(m + 1, 0);
    vector<char> inSet(m + 1, 0);
    auto add = [&](int idx, int delta) {
        for (int i = idx; i <= m; i += i & -i) bit[i] += delta;
    };
    auto sum = [&](int idx) {
        int s = 0;
        for (int i = idx; i > 0; i -= i & -i) s += bit[i];
        return s;
    };
    int total = 0;
    int highestPow = 1;
    while ((highestPow << 1) <= m) highestPow <<= 1;
    string out;
    out.reserve((size_t)Q * 8);
    for (int i = 0; i < Q; i++) {
        char c = ops[i];
        long long v = params[i];
        if (c == 'I') {
            int pos = (int)(lower_bound(vals.begin(), vals.end(), v) - vals.begin()) + 1;
            if (!inSet[pos]) { inSet[pos] = 1; add(pos, 1); total++; }
        } else if (c == 'D') {
            int idx = (int)(lower_bound(vals.begin(), vals.end(), v) - vals.begin());
            if (idx < m && vals[idx] == v && inSet[idx + 1]) { inSet[idx + 1] = 0; add(idx + 1, -1); total--; }
        } else if (c == 'C') {
            int pos = (int)(lower_bound(vals.begin(), vals.end(), v) - vals.begin());
            out += to_string(sum(pos));
            out.push_back('\n');
        } else { // K
            long long k = v;
            if (k < 1 || k > total) {
                out += "invalid\n";
            } else {
                int idx = 0;
                long long kk = k;
                for (int step = highestPow; step > 0; step >>= 1) {
                    int nxt = idx + step;
                    if (nxt <= m && bit[nxt] < kk) {
                        idx = nxt;
                        kk -= bit[nxt];
                    }
                }
                // found position idx+1, value vals[idx]
                out += to_string(vals[idx]);
                out.push_back('\n');
            }
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
