#include <bits/stdc++.h>
using namespace std;
static const int MAXV = 100000;
static int pref[MAXV + 1];
int main() {
    int N, Q;
    if (scanf("%d %d", &N, &Q) != 2) return 0;
    bitset<MAXV + 1> reach;
    reach[0] = 1;
    for (int i = 0; i < N; ++i) {
        int a;
        scanf("%d", &a);
        if (a <= MAXV) reach |= (reach << a);
    }
    pref[0] = reach[0] ? 1 : 0;
    for (int v = 1; v <= MAXV; ++v) pref[v] = pref[v - 1] + (reach[v] ? 1 : 0);
    string out;
    out.reserve((size_t)Q * 4);
    for (int i = 0; i < Q; ++i) {
        int B, E;
        scanf("%d %d", &B, &E);
        int ans = pref[E] - (B > 0 ? pref[B - 1] : 0);
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
