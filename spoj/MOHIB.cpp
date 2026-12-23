#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        long long x, A;
        scanf("%lld %lld", &x, &A);
        long long n = A - x;
        long long sum = (A + 1) * n;
        long long others = n * (n - 1) / 2;
        long long ans = sum - others;
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
