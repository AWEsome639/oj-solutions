#include <bits/stdc++.h>
using namespace std;

struct FastInput {
    static const int SZ = 1 << 20;
    char buf[SZ]; int pos, len;
    FastInput(): pos(0), len(0) {}
    inline int gc() {
        if (pos >= len) { len = (int)fread(buf, 1, SZ, stdin); pos = 0; if (len <= 0) return -1; }
        return buf[pos++];
    }
    inline int readInt() {
        int c = gc();
        while (c <= ' ' && c != -1) c = gc();
        int sign = 1;
        if (c == '-') { sign = -1; c = gc(); }
        int x = 0;
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
        return x * sign;
    }
};

int main() {
    freopen("paint.in", "r", stdin);
    freopen("paint.out", "w", stdout);
    FastInput in;
    int T = in.readInt();
    string out;
    out.reserve(1 << 24);
    char nb[16];
    while (T--) {
        int n = in.readInt(), m = in.readInt(), q = in.readInt();
        vector<int> rowColor(n + 1, 0), colColor(m + 1, 0);
        vector<int> rowTime(n + 1, 0), colTime(m + 1, 0);
        for (int t = 1; t <= q; ++t) {
            int opt = in.readInt(), x = in.readInt(), c = in.readInt();
            if (opt == 0) { rowColor[x] = c; rowTime[x] = t; }
            else { colColor[x] = c; colTime[x] = t; }
        }
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= m; ++j) {
                int ans = (rowTime[i] >= colTime[j]) ? rowColor[i] : colColor[j];
                if (j > 1) out += ' ';
                int len = 0;
                if (ans == 0) nb[len++] = '0';
                else {
                    int x = ans < 0 ? -ans : ans;
                    while (x > 0) { nb[len++] = (char)('0' + x % 10); x /= 10; }
                    if (ans < 0) out += '-';
                }
                while (len--) out += nb[len];
            }
            out += '\n';
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
