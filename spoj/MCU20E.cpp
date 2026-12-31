#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Seg { ll a, b; int v; };
struct Block { ll rs, re; int v; };

static ll W, Rows;
static map<ll, vector<Seg>> specials;
static vector<Block> blocks;
static vector<pair<int,ll>> out;

static void pushRun(int v, ll len) {
    if (len <= 0) return;
    if (!out.empty() && out.back().first == v) out.back().second += len;
    else out.push_back(make_pair(v, len));
}

static int valAt(ll r, ll c) {
    map<ll, vector<Seg>>::iterator it = specials.find(r);
    if (it != specials.end()) {
        const vector<Seg>& v = it->second;
        int lo = 0, hi = (int)v.size() - 1;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            if (v[mid].b <= c) lo = mid + 1; else hi = mid;
        }
        return v[lo].v;
    }
    int lo = 0, hi = (int)blocks.size() - 1;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        if (blocks[mid].re < r) lo = mid + 1; else hi = mid;
    }
    return blocks[lo].v;
}

static void collectBounds(ll r, vector<ll>& bp) {
    map<ll, vector<Seg>>::iterator it = specials.find(r);
    if (it == specials.end()) return;
    const vector<Seg>& v = it->second;
    for (size_t i = 1; i < v.size(); i++) {
        ll b = v[i].a;
        bp.push_back(b - 1);
        bp.push_back(b);
        bp.push_back(b + 1);
    }
}

static void doRow(ll r) {
    vector<ll> bp;
    bp.reserve(64);
    bp.push_back(0);
    bp.push_back(W);
    ll lo = (r > 0) ? r - 1 : 0;
    ll hi = (r + 1 < Rows) ? r + 1 : Rows - 1;
    for (ll rr = lo; rr <= hi; rr++) collectBounds(rr, bp);
    for (size_t i = 0; i < bp.size(); i++) {
        if (bp[i] < 0) bp[i] = 0;
        if (bp[i] > W) bp[i] = W;
    }
    sort(bp.begin(), bp.end());
    bp.erase(unique(bp.begin(), bp.end()), bp.end());
    for (size_t i = 0; i + 1 < bp.size(); i++) {
        ll a = bp[i], b = bp[i + 1];
        if (a >= b) continue;
        ll c = a;
        int center = valAt(r, c);
        int best = 0;
        for (ll rr = lo; rr <= hi; rr++) {
            for (int dc = -1; dc <= 1; dc++) {
                ll cc = c + dc;
                if (cc < 0 || cc >= W) continue;
                int d = center - valAt(rr, cc);
                if (d < 0) d = -d;
                if (d > best) best = d;
            }
        }
        pushRun(best, b - a);
    }
}

int main() {
    ll w;
    bool firstImage = true;
    while (scanf("%lld", &w) == 1) {
        if (w == 0) break;
        W = w;
        specials.clear();
        blocks.clear();
        out.clear();
        ll tot = 0;
        vector<ll> st;
        vector<ll> ln;
        vector<int> vl;
        while (true) {
            ll v, l;
            if (scanf("%lld %lld", &v, &l) != 2) break;
            if (v == 0 && l == 0) break;
            st.push_back(tot);
            ln.push_back(l);
            vl.push_back((int)v);
            tot += l;
        }
        Rows = tot / W;
        int R = (int)st.size();
        for (int i = 0; i < R; i++) {
            ll s = st[i], e = st[i] + ln[i];
            int v = vl[i];
            ll r1 = s / W, r2 = (e - 1) / W;
            if (r1 == r2) {
                if (s % W == 0 && ln[i] == W) {
                    Block bd; bd.rs = r1; bd.re = r1; bd.v = v;
                    blocks.push_back(bd);
                } else {
                    Seg sg; sg.a = s % W; sg.b = (s % W) + ln[i]; sg.v = v;
                    specials[r1].push_back(sg);
                }
            } else {
                Seg sg; sg.a = s % W; sg.b = W; sg.v = v;
                specials[r1].push_back(sg);
                if (r2 - 1 >= r1 + 1) {
                    Block bd; bd.rs = r1 + 1; bd.re = r2 - 1; bd.v = v;
                    blocks.push_back(bd);
                }
                ll endc = e - r2 * W;
                if (endc == W) {
                    Block bd; bd.rs = r2; bd.re = r2; bd.v = v;
                    blocks.push_back(bd);
                } else {
                    Seg sg2; sg2.a = 0; sg2.b = endc; sg2.v = v;
                    specials[r2].push_back(sg2);
                }
            }
        }
        sort(blocks.begin(), blocks.end(), [](const Block& x, const Block& y) { return x.rs < y.rs; });
        for (map<ll, vector<Seg>>::iterator it = specials.begin(); it != specials.end(); ++it)
            sort(it->second.begin(), it->second.end(), [](const Seg& x, const Seg& y) { return x.a < y.a; });

        set<ll> U;
        for (map<ll, vector<Seg>>::iterator it = specials.begin(); it != specials.end(); ++it) {
            ll r = it->first;
            if (r > 0) U.insert(r - 1);
            U.insert(r);
            if (r + 1 < Rows) U.insert(r + 1);
        }
        for (size_t i = 0; i < blocks.size(); i++) {
            ll cand[6] = {blocks[i].rs - 1, blocks[i].rs, blocks[i].rs + 1, blocks[i].re - 1, blocks[i].re, blocks[i].re + 1};
            for (int k = 0; k < 6; k++) {
                ll r = cand[k];
                if (r >= 0 && r < Rows) U.insert(r);
            }
        }

        ll prev = 0;
        for (set<ll>::iterator it = U.begin(); it != U.end(); ++it) {
            ll r = *it;
            if (r > prev) pushRun(0, (r - prev) * W);
            doRow(r);
            prev = r + 1;
        }
        if (prev < Rows) pushRun(0, (Rows - prev) * W);

        printf("%lld\n", W);
        for (size_t i = 0; i < out.size(); i++) printf("%d %lld\n", out[i].first, out[i].second);
        printf("0 0\n");
        firstImage = false;
    }
    printf("0\n");
    return 0;
}
