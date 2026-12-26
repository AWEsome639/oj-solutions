#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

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
    vector<ll> L(N + 1, 0), R(N + 1, 0);
    for (int i = 2; i <= N; i++) L[i] = nextInt();
    for (int i = 1; i <= N - 1; i++) R[i] = nextInt();

    const ll INF = (1LL << 62);
    vector<ll> prefMinR(N + 1, INF), sufMinL(N + 2, INF);
    for (int i = 1; i <= N - 1; i++) {
        prefMinR[i] = min(prefMinR[i - 1], R[i]);
    }
    for (int i = N; i >= 2; i--) {
        sufMinL[i] = min(sufMinL[i + 1], L[i]);
    }

    string out;
    out.reserve((size_t)Q * 12);
    while (Q--) {
        int s = nextInt(), t = nextInt();
        ll ans;
        if (s < t) {
            ans = R[s];
            if (s > 1) {
                ans = min(ans, L[s] + prefMinR[s - 1]);
            }
        } else {
            ans = L[s];
            if (s < N) {
                ans = min(ans, R[s] + sufMinL[s + 1]);
            }
        }
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
