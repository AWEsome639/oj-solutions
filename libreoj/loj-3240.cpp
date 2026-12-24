#include <bits/stdc++.h>
using namespace std;
// COCI 2019/2020 #3 Drvca: partition sorted numbers into two non-empty arithmetic sequences.
int n;
vector<int> a, A, B;
bool check(int x, long long d, vector<int>& s, vector<int>& t) {
    s.clear(); t.clear();
    vector<int> rem;
    for (int v : a) {
        if ((long long)v == x) { s.push_back(v); x = (int)((long long)x + d); }
        else rem.push_back(v);
    }
    if (rem.empty()) {
        t.clear();
        if (s.size() >= 2) { t.push_back(s.back()); s.pop_back(); return true; }
        return true; // handled by caller (will move last if needed)
    }
    multiset<int> p(rem.begin(), rem.end());
    map<int,int> cnt; int tot = 0;
    auto add = [&](int v) { if (cnt[v]++ == 0) ++tot; };
    auto del = [&](int v) { auto it = cnt.find(v); if (--(it->second) == 0) { cnt.erase(it); --tot; } };
    if (p.size() >= 2) {
        auto it = p.begin(), jt = next(it);
        for (; jt != p.end(); ++it, ++jt) add(*jt - *it);
    }
    if (tot <= 1) { t.assign(p.begin(), p.end()); return true; }
    while (s.size() > 1) {
        int v = s.back(); s.pop_back();
        auto it = p.lower_bound(v);
        if (it != p.end()) add(*it - v);
        if (it != p.begin()) {
            auto pr = prev(it);
            add(v - *pr);
            if (it != p.end()) del(*it - *pr);
        }
        p.insert(it, v);
        if (tot <= 1) { t.assign(p.begin(), p.end()); return true; }
    }
    return false;
}
int main() {
    if (scanf("%d", &n) != 1) return 0;
    a.resize(n);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    sort(a.begin(), a.end());
    if (n == 2) { printf("1\n%d\n1\n%d\n", a[0], a[1]); return 0; }
    vector<int> s, t;
    bool ok = false;
    long long d1 = (long long)a[1] - a[0], d2 = (long long)a[2] - a[0], d3 = (long long)a[2] - a[1];
    if (check(a[0], d1, s, t)) ok = true;
    else if (check(a[0], d2, s, t)) ok = true;
    else if (check(a[1], d3, s, t)) ok = true;
    if (!ok) { puts("-1"); return 0; }
    if (t.empty()) {
        if (s.size() >= 2) { t.push_back(s.back()); s.pop_back(); }
    }
    if (s.empty() || t.empty()) { puts("-1"); return 0; }
    printf("%d\n", (int)s.size());
    for (size_t i = 0; i < s.size(); i++) printf("%d%c", s[i], i + 1 == s.size() ? '\n' : ' ');
    printf("%d\n", (int)t.size());
    for (size_t i = 0; i < t.size(); i++) printf("%d%c", t[i], i + 1 == t.size() ? '\n' : ' ');
    return 0;
}
