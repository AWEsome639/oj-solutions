#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static inline int digitSum(ull x) {
    int s = 0;
    while (x > 0) { s += (int)(x % 10); x /= 10; }
    return s;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    out.reserve(T * 22);
    while (T--) {
        ull n;
        scanf("%llu", &n);
        ull x = n;
        while (true) {
            int s = digitSum(x);
            if (s > 0 && x % (ull)s == 0) break;
            ++x;
        }
        out += to_string(x);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
