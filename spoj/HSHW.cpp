#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
struct Frac { ll num, den; }; // den > 0
static bool lessFrac(const Frac &a, const Frac &b) { return (i128)a.num * b.den < (i128)b.num * a.den; }
static bool equalFrac(const Frac &a, const Frac &b) { return (i128)a.num * b.den == (i128)b.num * a.den; }
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        int N;
        scanf("%d", &N);
        vector<ll> a(N);
        for (int i = 0; i < N; ++i) scanf("%lld", &a[i]);
        sort(a.begin(), a.end());
        vector<int> idxs = {0, 1, N - 2, N - 1};
        // boundary around sign change
        int firstPos = -1, lastNeg = -1;
        for (int i = 0; i < N; ++i) {
            if (a[i] > 0) { firstPos = i; break; }
        }
        if (firstPos == -1) firstPos = N;
        lastNeg = firstPos - 1;
        for (int k = 0; k < 2; ++k) {
            if (lastNeg - k >= 0) idxs.push_back(lastNeg - k);
            if (firstPos + k < N) idxs.push_back(firstPos + k);
        }
        sort(idxs.begin(), idxs.end());
        idxs.erase(unique(idxs.begin(), idxs.end()), idxs.end());
        ll maxProd = LLONG_MIN, minProd = LLONG_MAX;
        ll maxPx = 0, maxPy = 0, minPx = 0, minPy = 0;
        auto considerProd = [&](ll x, ll y) {
            ll p = x * y;
            if (x > y) swap(x, y); // for product output lowest x first
            if (p > maxProd || (p == maxProd && x < maxPx)) { maxProd = p; maxPx = x; maxPy = y; }
            if (p < minProd || (p == minProd && x < minPx)) { minProd = p; minPx = x; minPy = y; }
        };
        bool firstQ = true;
        Frac maxQ{0,1}, minQ{0,1};
        ll maxQx = 0, maxQy = 0, minQx = 0, minQy = 0;
        for (int ii = 0; ii < (int)idxs.size(); ++ii) {
            int i = idxs[ii];
            for (int jj = ii + 1; jj < (int)idxs.size(); ++jj) {
                int j = idxs[jj];
                considerProd(a[i], a[j]);
            }
        }
        for (int ii = 0; ii < (int)idxs.size(); ++ii) {
            int i = idxs[ii];
            for (int jj = 0; jj < (int)idxs.size(); ++jj) {
                if (ii == jj) continue;
                int j = idxs[jj];
                ll x = a[i], y = a[j];
                Frac f;
                if (y > 0) f = {x, y};
                else f = {-x, -y};
                if (firstQ) {
                    firstQ = false; maxQ = minQ = f; maxQx = minQx = x; maxQy = minQy = y;
                } else {
                    if (lessFrac(maxQ, f) || (equalFrac(maxQ, f) && x < maxQx)) { maxQ = f; maxQx = x; maxQy = y; }
                    if (lessFrac(f, minQ) || (equalFrac(minQ, f) && x < minQx)) { minQ = f; minQx = x; minQy = y; }
                }
            }
        }
        out += "Case " + to_string(tc) + ":\n";
        out += to_string(maxPx) + " " + to_string(maxPy) + "\n";
        out += to_string(minPx) + " " + to_string(minPy) + "\n";
        out += to_string(maxQx) + " " + to_string(maxQy) + "\n";
        out += to_string(minQx) + " " + to_string(minQy) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
