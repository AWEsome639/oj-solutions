#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    if (!(cin >> N)) return 0;
    int cnt = 0;
    while ((N & 1LL) == 0) { ++cnt; N >>= 1; }
    cout << cnt << "\n";
    return 0;
}
