#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef array<ll, 3> Range;

static vector<Range> segs;

// Number of references that are <= n over all stored ranges.
static ll prefixCount(ll n) {
    if (n < 0) return 0;
    ll total = 0;
    for (size_t i = 0; i < segs.size(); ++i) {
        ll x = segs[i][0], y = segs[i][1], z = segs[i][2];
        if (n < x) continue;
        ll up = (n < y) ? n : y;
        total += (up - x) / z + 1;
    }
    return total;
}

// Every value appears an even number of times except at most one,
// so the parity of the prefix count is 0 before that value and 1 from it on.
static void solveSet() {
    if (segs.empty()) return;
    ll hi = 0;
    for (size_t i = 0; i < segs.size(); ++i) {
        if (segs[i][1] > hi) hi = segs[i][1];
    }
    if ((prefixCount(hi) & 1LL) == 0) {
        fputs("no corruption\n", stdout);
        segs.clear();
        return;
    }
    ll lo = 0, hi2 = hi;
    while (lo < hi2) {
        ll mid = lo + (hi2 - lo) / 2;
        if (prefixCount(mid) & 1LL) hi2 = mid;
        else lo = mid + 1;
    }
    ll ans = lo;
    ll cnt = prefixCount(ans) - prefixCount(ans - 1);
    printf("%lld %lld\n", ans, cnt);
    segs.clear();
}

int main() {
    string line;
    while (getline(cin, line)) {
        bool blank = true;
        for (size_t i = 0; i < line.size(); ++i) {
            unsigned char c = (unsigned char)line[i];
            if (c != ' ' && c != '\t' && c != '\r' && c != '\n' &&
                c != '\f' && c != '\v') {
                blank = false;
                break;
            }
        }
        if (blank) {
            solveSet();
            continue;
        }
        ll x = 0, y = 0, z = 0;
        if (sscanf(line.c_str(), "%lld %lld %lld", &x, &y, &z) == 3) {
            segs.push_back(Range{{x, y, z}});
        }
    }
    solveSet();
    return 0;
}
