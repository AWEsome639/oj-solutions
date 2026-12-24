#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll cuts(ll n) {
    ll c = 0;
    while (n > 1) { n = (n + 1) / 2; ++c; }
    return c;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        ll N, M, K;
        scanf("%lld %lld %lld", &N, &M, &K);
        ll bare = N * M * K - 1;
        ll knife = cuts(N) + cuts(M) + cuts(K);
        out += "Case #" + to_string(tc) + ": " + to_string(bare) + " " + to_string(knife) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
