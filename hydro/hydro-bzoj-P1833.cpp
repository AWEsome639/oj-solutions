#include <bits/stdc++.h>
using namespace std;
long long cnt[10];
void countUpTo(long long n, long long sign) {
    if (n <= 0) return;
    for (long long factor = 1; factor <= n; factor *= 10) {
        long long lower = n % factor;
        long long cur = (n / factor) % 10;
        long long higher = n / (factor * 10);
        for (int d = 1; d <= 9; d++) {
            long long add = higher * factor;
            if (cur > d) add += factor;
            else if (cur == d) add += lower + 1;
            cnt[d] += sign * add;
        }
        long long add0 = 0;
        if (higher > 0) {
            add0 = (higher - 1) * factor;
            if (cur > 0) add0 += factor;
            else add0 += lower + 1;
        }
        cnt[0] += sign * add0;
        if (factor > n / 10) break;
    }
}
int main() {
    long long a, b;
    if (!(cin >> a >> b)) return 0;
    countUpTo(b, 1);
    countUpTo(a - 1, -1);
    for (int d = 0; d < 10; d++) {
        if (d) cout << ' ';
        cout << cnt[d];
    }
    cout << "\n";
    return 0;
}
