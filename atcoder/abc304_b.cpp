#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    if (!(cin >> N)) return 0;
    if (N < 1000) { cout << N << "\n"; return 0; }
    long long p = 1;
    long long t = N;
    while (t >= 1000) { t /= 10; p *= 10; }
    cout << (N / p) * p << "\n";
    return 0;
}
