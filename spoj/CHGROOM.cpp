#include <iostream>
using namespace std;

static int omega(long long x) {
    int cnt = 0;
    if (x % 2 == 0) {
        while (x % 2 == 0) { ++cnt; x /= 2; }
    }
    for (long long d = 3; d * d <= x; d += 2) {
        while (x % d == 0) { ++cnt; x /= d; }
    }
    if (x > 1) ++cnt;
    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long q;
    while (cin >> q) {
        int w = omega(q);
        // Losing position: exactly two prime factors counted with multiplicity.
        if (w == 2) cout << "MARIAN\n";
        else cout << "ANNE\n";
    }
    return 0;
}
