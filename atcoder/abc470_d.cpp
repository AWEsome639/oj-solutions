#include <bits/stdc++.h>
using namespace std;

static char ibuf[1 << 20];
static size_t ipos = 0, ilen = 0;

inline char getch() {
    if (ipos >= ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return 0;
    }
    return ibuf[ipos++];
}

inline int nextInt() {
    char c;
    do {
        c = getch();
    } while (c && c <= ' ');
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getch();
    }
    return x;
}

int main() {
    int N = nextInt(), Q = nextInt();
    vector<int> p(N + 1), inv(N + 1);
    for (int i = 1; i <= N; i++) {
        p[i] = nextInt();
        inv[p[i]] = i;
    }

    while (Q--) {
        int type = nextInt();
        if (type == 1) {
            int x = nextInt(), y = nextInt();
            int valx = p[x], valy = p[y];
            swap(p[x], p[y]);
            inv[valx] = y;
            inv[valy] = x;
        } else {
            swap(p, inv);
        }
    }

    string out;
    out.reserve((size_t)N * 8 + 2);
    for (int i = 1; i <= N; i++) {
        if (i > 1) out.push_back(' ');
        out += to_string(p[i]);
    }
    out.push_back('\n');
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
