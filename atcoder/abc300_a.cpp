#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, A, B;
    if (!(cin >> N >> A >> B)) return 0;
    for (int i = 1; i <= N; ++i) { int c; cin >> c; if (c == A + B) { cout << i << "\n"; return 0; } }
    return 0;
}
