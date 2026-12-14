#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll gcdll(ll a, ll b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) { ll t = a % b; a = b; b = t; }
    return a;
}

pair<ll,ll> frac(ll num, ll den) {
    if (den < 0) { num = -num; den = -den; }
    if (num == 0) return make_pair(0LL, 1LL);
    ll g = gcdll(num, den);
    return make_pair(num / g, den / g);
}

struct Edge { ll dx, dy; };

struct Coder {
    map<tuple<ll,ll,ll,ll,ll,ll>, int> mp;
    int getId(ll r1, ll r2, ll c1, ll c2, ll d1, ll d2) {
        auto t = make_tuple(r1, r2, c1, c2, d1, d2);
        auto it = mp.find(t);
        if (it != mp.end()) return it->second;
        int id = (int)mp.size();
        mp[t] = id;
        return id;
    }
};

vector<Edge> edges(const vector<pair<ll,ll>>& pts) {
    vector<Edge> e;
    for (int i = 0; i + 1 < (int)pts.size(); i++) {
        e.push_back({pts[i+1].first - pts[i].first, pts[i+1].second - pts[i].second});
    }
    return e;
}

vector<int> encode(const vector<Edge>& e, Coder& c, bool reflect) {
    vector<int> res;
    for (int i = 0; i + 1 < (int)e.size(); i++) {
        ll ax = e[i].dx, ay = e[i].dy;
        ll bx = e[i+1].dx, by = e[i+1].dy;
        ll La = ax*ax + ay*ay;
        ll Lb = bx*bx + by*by;
        ll cross = ax*by - ay*bx;
        ll dot = ax*bx + ay*by;
        if (reflect) cross = -cross;
        pair<ll,ll> r = frac(Lb, La);
        pair<ll,ll> cfr = frac(cross, La);
        pair<ll,ll> dfr = frac(dot, La);
        res.push_back(c.getId(r.first, r.second, cfr.first, cfr.second, dfr.first, dfr.second));
    }
    return res;
}

vector<int> kmpFail(const vector<int>& p) {
    int n = (int)p.size();
    vector<int> f(n, 0);
    for (int i = 1; i < n; i++) {
        int j = f[i-1];
        while (j > 0 && p[i] != p[j]) j = f[j-1];
        if (p[i] == p[j]) j++;
        f[i] = j;
    }
    return f;
}

void collectMatches(const vector<int>& text, const vector<int>& pat,
                     vector<char>& hit) {
    if (pat.empty()) {
        for (int i = 0; i < (int)text.size() + 1; i++) hit[i] = 1;
        return;
    }
    vector<int> f = kmpFail(pat);
    int j = 0;
    for (int i = 0; i < (int)text.size(); i++) {
        while (j > 0 && text[i] != pat[j]) j = f[j-1];
        if (text[i] == pat[j]) j++;
        if (j == (int)pat.size()) {
            int start = i - j + 1;
            hit[start] = 1;
            j = f[j-1];
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<pair<ll,ll>>> pats(m);
    for (int i = 0; i < m; i++) {
        int k; cin >> k;
        pats[i].resize(k);
        for (int j = 0; j < k; j++) cin >> pats[i][j].first >> pats[i][j].second;
    }
    vector<pair<ll,ll>> target(n);
    for (int i = 0; i < n; i++) cin >> target[i].first >> target[i].second;

    Coder c;
    vector<Edge> te = edges(target);
    vector<int> tcode = encode(te, c, false);

    for (int i = 0; i < m; i++) {
        int k = (int)pats[i].size();
        if (k == 1) { cout << n << "\n"; continue; }
        if (k == 2) { cout << n - 1 << "\n"; continue; }
        vector<Edge> pe = edges(pats[i]);
        vector<int> pn = encode(pe, c, false);
        vector<int> pr = encode(pe, c, true);
        int slots = n - 1;
        vector<char> hit(slots, 0);
        collectMatches(tcode, pn, hit);
        collectMatches(tcode, pr, hit);
        int ans = 0;
        for (int x = 0; x < slots; x++) ans += hit[x];
        cout << ans << "\n";
    }
    return 0;
}
// Time: O((n + total pattern length) * log), Memory: O(n + total pattern length)
