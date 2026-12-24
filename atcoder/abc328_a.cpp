#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, X;
    if (!(cin >> N >> X)) return 0;
    long long total = 0;
    for (int i = 0; i < N; ++i) { int s; cin >> s; if (s <= X) total += s; }
    cout << total << "\n";
    return 0;
}
