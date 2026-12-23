#include <bits/stdc++.h>
using namespace std;
int main() {
    const int MAXN = 1000000;
    vector<int> tau(MAXN + 1, 0);
    for (int i = 1; i <= MAXN; ++i)
        for (int j = i; j <= MAXN; j += i) ++tau[j];
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        long long N;
        scanf("%lld", &N);
        long long n = N < 0 ? -N : N;
        if (n == 0) out += "Impossible\n";
        else if (n == 1) out += "0\n";
        else out += to_string(tau[(int)n] - 1) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
