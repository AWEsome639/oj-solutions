#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 i128;

struct Pt { ll x, y; };

static inline Pt sub(const Pt& a, const Pt& b) { Pt r = {a.x - b.x, a.y - b.y}; return r; }
static inline i128 cross(const Pt& a, const Pt& b) { return (i128)a.x * b.y - (i128)a.y * b.x; }
static inline i128 dot(const Pt& a, const Pt& b) { return (i128)a.x * b.x + (i128)a.y * b.y; }
static inline int sgn(i128 v) { return (v > 0) - (v < 0); }

// Exact rational parameter along the candidate line (denominator > 0).
struct Frac { ll num, den; };
static inline bool fracLess(const Frac& a, const Frac& b) {
    return (i128)a.num * b.den < (i128)b.num * a.den;
}
static inline bool fracEq(const Frac& a, const Frac& b) {
    return (i128)a.num * b.den == (i128)b.num * a.den;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<Pt> p(n);
    for (int i = 0; i < n; i++) scanf("%lld %lld", &p[i].x, &p[i].y);

    long double ans = 0;
    vector<int> side(n);
    vector<Frac> vparam(n);
    vector<Frac> events, crossings;
    vector<pair<Frac, Frac> > branges;

    for (int va = 0; va < n; va++) {
        for (int vb = va + 1; vb < n; vb++) {
            Pt o = p[va];
            Pt d = sub(p[vb], p[va]);
            i128 norm2 = dot(d, d);
            for (int i = 0; i < n; i++) {
                Pt rel = sub(p[i], o);
                side[i] = sgn(cross(d, rel));
                vparam[i].num = (ll)dot(rel, d);
                vparam[i].den = (ll)norm2;
            }
            events.clear();
            crossings.clear();
            branges.clear();
            for (int i = 0; i < n; i++)
                if (side[i] == 0) events.push_back(vparam[i]);

            for (int i = 0; i < n; i++) {
                int j = (i + 1) % n;
                if (side[i] != 0 && side[j] != 0 && side[i] != side[j]) {
                    // proper transversal intersection of edge (i,j) with the line
                    Pt e = sub(p[j], p[i]);
                    i128 num = cross(sub(p[i], o), e);
                    i128 den = cross(d, e);
                    if (den < 0) { num = -num; den = -den; }
                    Frac f;
                    f.num = (ll)num; f.den = (ll)den;
                    events.push_back(f);
                    crossings.push_back(f);
                } else if (side[i] == 0 && side[j] == 0) {
                    // polygon edge lying on the candidate line
                    Frac l = vparam[i], r = vparam[j];
                    if (fracLess(r, l)) swap(l, r);
                    branges.push_back(make_pair(l, r));
                    int before = (i - 1 + n) % n;
                    int after = (j + 1) % n;
                    if (side[before] != side[after]) crossings.push_back(r);
                }
            }
            // isolated vertices on the line where the boundary crosses it
            for (int i = 0; i < n; i++) {
                if (side[i] != 0) continue;
                int before = (i - 1 + n) % n;
                int after = (i + 1) % n;
                if (side[before] != 0 && side[after] != 0 &&
                    side[before] != side[after])
                    crossings.push_back(vparam[i]);
            }

            sort(events.begin(), events.end(), fracLess);
            events.erase(unique(events.begin(), events.end(), fracEq), events.end());
            int m = (int)events.size();
            if (m < 2) continue;
            vector<unsigned char> toggle(m, 0);
            vector<int> bdiff(m + 1, 0);
            for (size_t k = 0; k < crossings.size(); k++) {
                int idx = (int)(lower_bound(events.begin(), events.end(), crossings[k], fracLess) - events.begin());
                toggle[idx] ^= 1;
            }
            for (size_t k = 0; k < branges.size(); k++) {
                int l = (int)(lower_bound(events.begin(), events.end(), branges[k].first, fracLess) - events.begin());
                int r = (int)(lower_bound(events.begin(), events.end(), branges[k].second, fracLess) - events.begin());
                ++bdiff[l];
                --bdiff[r];
            }
            long double dirLen = sqrtl((long double)norm2);
            bool inside = false;
            int bcount = 0;
            int runStart = -1;
            for (int k = 0; k + 1 < m; k++) {
                if (toggle[k]) inside = !inside;
                bcount += bdiff[k];
                bool contained = inside || bcount > 0;
                if (contained) {
                    if (runStart == -1) runStart = k;
                    long double t1 = (long double)events[k + 1].num / (long double)events[k + 1].den;
                    long double t0 = (long double)events[runStart].num / (long double)events[runStart].den;
                    long double len = (t1 - t0) * dirLen;
                    if (len > ans) ans = len;
                } else {
                    runStart = -1;
                }
            }
        }
    }
    printf("%.12Lf\n", ans);
    return 0;
}
// Time: O(n^3 log n) exact sweep over lines through every vertex pair, Memory: O(n)
