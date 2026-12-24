#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, L;
    if (!(cin >> N >> L)) return 0;
    int cnt = 0;
    for (int i = 0; i < N; ++i) { int a; cin >> a; if (a >= L) ++cnt; }
    cout << cnt << "\n";
    return 0;
}
