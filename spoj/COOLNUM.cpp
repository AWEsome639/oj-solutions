#include <bits/stdc++.h>
using namespace std;
int main() {
    long long a, b;
    cin >> a >> b;
    int cnt = 0;
    for (long long k = 1;; ++k) {
        long long p = 1;
        for (int i = 0; i < 6; ++i) p *= k;
        if (p > b) break;
        if (p >= a) ++cnt;
    }
    cout << cnt << '\n';
    return 0;
}
