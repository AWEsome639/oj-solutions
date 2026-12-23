#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static ull getTerm(ull a, ull b, ull n) {
    if (n == 0) return a;
    if (n == 1) return b;
    ull x = a, y = b, k = 0;
    while (true) {
        if (n == k) return x;
        if (n == k + 1) return y;
        if (x == 0 && y == 0) return 0;
        if (y == 0) {
            ull r = (n - k) % 3;
            return (r == 1) ? 0 : x;
        }
        if (x == y) {
            ull r = (n - k) % 3;
            return (r == 2) ? 0 : x;
        }
        if (x < y) {
            ull nx = y, ny = y - x;
            k += 1; x = nx; y = ny;
            continue;
        }
        // x > y > 0
        ull twoY = 2 * y;
        if (x >= twoY) {
            ull B = x / twoY;
            ull maxSteps = 3 * B;
            if (n - k <= maxSteps) {
                ull t = n - k;
                ull j = t / 3, rem = t % 3;
                if (rem == 0) return x - 2 * j * y;
                if (rem == 1) return y;
                return x - (2 * j + 1) * y;
            }
            k += maxSteps;
            x -= 2 * B * y;
            continue;
        } else {
            ull nx = y, ny = x - y;
            k += 1; x = nx; y = ny;
            continue;
        }
    }
}
int main() {
    ull a, b;
    if (scanf("%llu %llu", &a, &b) != 2) return 0;
    int q;
    scanf("%d", &q);
    string out;
    out.reserve((size_t)q * 22);
    while (q--) {
        ull n;
        scanf("%llu", &n);
        ull ans = getTerm(a, b, n);
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
