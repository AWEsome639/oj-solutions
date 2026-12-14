#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Pt {
    ll x, y;
    Pt operator+(const Pt& o) const { return {x+o.x, y+o.y}; }
    Pt operator-(const Pt& o) const { return {x-o.x, y-o.y}; }
    Pt operator-() const { return {-x, -y}; }
    bool operator<(const Pt& o) const { return x!=o.x ? x<o.x : y<o.y; }
    bool operator==(const Pt& o) const { return x==o.x && y==o.y; }
};

ll cross(const Pt& a, const Pt& b) { return a.x*b.y - a.y*b.x; }

vector<Pt> convexHull(vector<Pt> p) {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    int m = p.size();
    if (m <= 2) return p;
    vector<Pt> h;
    for (int i = 0; i < m; i++) {
        while (h.size() >= 2 && cross(h.back()-h[h.size()-2], p[i]-h[h.size()-2]) <= 0)
            h.pop_back();
        h.push_back(p[i]);
    }
    int low = h.size()+1;
    for (int i = m-2; i >= 0; i--) {
        while ((int)h.size() >= low && cross(h.back()-h[h.size()-2], p[i]-h[h.size()-2]) <= 0)
            h.pop_back();
        h.push_back(p[i]);
    }
    h.pop_back();
    return h;
}

void rotateLowest(vector<Pt>& p) {
    int idx = 0;
    for (int i = 1; i < (int)p.size(); i++) {
        if (p[i].y < p[idx].y || (p[i].y == p[idx].y && p[i].x < p[idx].x)) idx = i;
    }
    rotate(p.begin(), p.begin()+idx, p.end());
}

vector<Pt> minkowski(vector<Pt> A, vector<Pt> B) {
    if (A.empty()) return B;
    if (B.empty()) return A;
    if (A.size() == 1 && B.size() == 1) return {A[0]+B[0]};
    rotateLowest(A); rotateLowest(B);
    int na = A.size(), nb = B.size();
    vector<Pt> ea(na), eb(nb);
    for (int i = 0; i < na; i++) ea[i] = A[(i+1)%na]-A[i];
    for (int i = 0; i < nb; i++) eb[i] = B[(i+1)%nb]-B[i];
    vector<Pt> res;
    Pt p = A[0]+B[0];
    res.push_back(p);
    int i = 0, j = 0;
    while (i < na || j < nb) {
        Pt nxt;
        if (i >= na) { nxt = p+eb[j]; j++; }
        else if (j >= nb) { nxt = p+ea[i]; i++; }
        else {
            ll c = cross(ea[i], eb[j]);
            if (c > 0) { nxt = p+ea[i]; i++; }
            else if (c < 0) { nxt = p+eb[j]; j++; }
            else { nxt = p+ea[i]+eb[j]; i++; j++; }
        }
        p = nxt;
        res.push_back(p);
    }
    res.pop_back();
    res = convexHull(res);
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;
    vector<vector<int>> ch(n+1);
    vector<Pt> leaf(n+1, {0,0});
    vector<int> kind(n+1, 0);
    for (int i = 1; i <= n; i++) {
        int k; cin >> k;
        if (k == 0) {
            kind[i] = 0;
            cin >> leaf[i].x >> leaf[i].y;
        } else {
            kind[i] = 1;
            ch[i].resize(k);
            for (int j = 0; j < k; j++) cin >> ch[i][j];
        }
    }
    vector<vector<Pt>> poly(n+1);
    for (int i = n; i >= 1; i--) {
        if (kind[i] == 0) {
            poly[i] = {leaf[i]};
        } else {
            int kc = ch[i].size();
            vector<vector<Pt>> neg(kc);
            for (int t = 0; t < kc; t++) {
                for (Pt p : poly[ch[i][t]]) neg[t].push_back(-p);
                neg[t] = convexHull(neg[t]);
            }
            vector<vector<Pt>> pref(kc+1), suff(kc+1);
            pref[0] = {{0,0}};
            for (int t = 0; t < kc; t++) pref[t+1] = minkowski(pref[t], neg[t]);
            suff[kc] = {{0,0}};
            for (int t = kc-1; t >= 0; t--) suff[t] = minkowski(suff[t+1], neg[t]);
            vector<Pt> all;
            for (int w = 0; w < kc; w++) {
                vector<Pt> base = minkowski(pref[w], suff[w+1]);
                vector<Pt> cand = minkowski(base, convexHull(poly[ch[i][w]]));
                for (Pt p : cand) all.push_back(p);
            }
            poly[i] = convexHull(all);
        }
    }
    ll ans = 0;
    for (Pt p : poly[1]) ans = max(ans, p.x*p.x + p.y*p.y);
    cout << ans << "\n";
    return 0;
}
// Time: O(n H^2), Memory: O(n H)
