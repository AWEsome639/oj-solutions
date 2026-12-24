#include <bits/stdc++.h>
using namespace std;
static bool like(int x) {
    int h = x / 100, t = (x / 10) % 10, o = x % 10;
    return h * t == o;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    for (int x = N; x <= 919; ++x) if (like(x)) { cout << x << "\n"; return 0; }
    return 0;
}
