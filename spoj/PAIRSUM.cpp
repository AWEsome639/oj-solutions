#include <bits/stdc++.h>
using namespace std;

using i128 = __int128_t;

static void printInt128(i128 x) {
    if (x == 0) {
        putchar('0');
        putchar('\n');
        return;
    }
    if (x < 0) {
        putchar('-');
        x = -x;
    }
    char buf[64];
    int len = 0;
    while (x > 0) {
        buf[len++] = char('0' + int(x % 10));
        x /= 10;
    }
    while (len--) putchar(buf[len]);
    putchar('\n');
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;

    vector<long long> prefSum(N + 1, 0);
    vector<long long> prefSq(N + 1, 0);

    for (int i = 1; i <= N; ++i) {
        long long x;
        cin >> x;
        prefSum[i] = prefSum[i - 1] + x;
        prefSq[i] = prefSq[i - 1] + x * x;
    }

    int M;
    cin >> M;

    while (M--) {
        int u, v;
        cin >> u >> v;

        long long s = prefSum[v + 1] - prefSum[u];
        long long q = prefSq[v + 1] - prefSq[u];

        i128 ans = ((i128)s * s + (i128)q) / 2;
        printInt128(ans);
    }

    return 0;
}
