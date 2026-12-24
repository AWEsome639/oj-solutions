#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int M, D, y, m, d;
    if (!(cin >> M >> D)) return 0;
    if (!(cin >> y >> m >> d)) return 0;
    ++d;
    if (d > D) { d = 1; ++m; }
    if (m > M) { m = 1; ++y; }
    cout << y << ' ' << m << ' ' << d << "\n";
    return 0;
}
