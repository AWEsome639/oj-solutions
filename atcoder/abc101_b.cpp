#include <bits/stdc++.h>
using namespace std;
int main() {
    long long N;
    if (!(cin >> N)) return 0;
    long long x = N, s = 0;
    while (x > 0) { s += x % 10; x /= 10; }
    cout << (N % s == 0 ? "Yes" : "No") << '\n';
    return 0;
}
