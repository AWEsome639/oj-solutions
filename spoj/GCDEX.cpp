#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MAXN = 1000000;
static int phi[MAXN + 1];
static ll h[MAXN + 1];
int main() {
    for (int i = 0; i <= MAXN; ++i) phi[i] = i;
    for (int p = 2; p <= MAXN; ++p) {
        if (phi[p] == p) {
            for (int j = p; j <= MAXN; j += p) phi[j] -= phi[j] / p;
        }
    }
    for (int k = 1; k <= MAXN; ++k) {
        ll ph = phi[k];
        for (int m = k, d = 1; m <= MAXN; m += k, ++d)
            h[m] += (ll)d * ph;
    }
    ll G = 0;
    for (int n = 1; n <= MAXN; ++n) {
        G += h[n] - n;
        h[n] = G;
    }
    int N;
    string out;
    while (scanf("%d", &N) == 1 && N != 0) {
        out += to_string(h[N]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
