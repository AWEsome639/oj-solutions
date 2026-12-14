#include <bits/stdc++.h>
using namespace std;

const long long L = 3600000LL;

long long parseDeg(const string& s) {
    int sign = 1;
    size_t i = 0;
    if (s[0] == '-') { sign = -1; i = 1; }
    else if (s[0] == '+') { i = 1; }
    string whole = "0", frac = "";
    size_t dot = s.find('.');
    if (dot == string::npos) {
        whole = s.substr(i);
    } else {
        whole = s.substr(i, dot - i);
        frac = s.substr(dot + 1);
    }
    while (frac.size() < 4) frac.push_back('0');
    if (frac.size() > 4) frac = frac.substr(0, 4);
    long long w = whole.empty() ? 0 : stoll(whole);
    long long f = stoll(frac);
    return sign * (w * 10000 + f);
}

long long norm(long long x) {
    x %= L;
    if (x < 0) x += L;
    return x;
}

bool verify(const map<long long, vector<long long>>& g1,
            const map<long long, vector<long long>>& g2, long long delta) {
    for (const auto& kv : g1) {
        const vector<long long>& A = kv.second;
        const vector<long long>& B = g2.at(kv.first);
        vector<long long> sh;
        for (long long a : A) sh.push_back(norm(a + delta));
        sort(sh.begin(), sh.end());
        if (sh != B) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    map<long long, vector<long long>> g1, g2;
    for (int i = 0; i < n; ++i) {
        string a, b;
        cin >> a >> b;
        g1[parseDeg(a)].push_back(parseDeg(b));
    }
    for (int i = 0; i < n; ++i) {
        string a, b;
        cin >> a >> b;
        g2[parseDeg(a)].push_back(parseDeg(b));
    }
    if (g1.size() != g2.size()) { cout << "Different\n"; return 0; }
    for (const auto& kv : g1) {
        if (!g2.count(kv.first) || g2.at(kv.first).size() != kv.second.size()) {
            cout << "Different\n"; return 0;
        }
    }
    for (auto& kv : g1) sort(kv.second.begin(), kv.second.end());
    for (auto& kv : g2) sort(kv.second.begin(), kv.second.end());

    long long refLat = 0;
    int refSize = INT_MAX;
    for (const auto& kv : g1) {
        if ((int)kv.second.size() < refSize) {
            refSize = kv.second.size();
            refLat = kv.first;
        }
    }
    vector<long long> A = g1.at(refLat);
    vector<long long> B = g2.at(refLat);

    bool same = false;
    if (refSize == 1) {
        long long delta = norm(B[0] - A[0]);
        same = verify(g1, g2, delta);
    } else {
        for (int j = 0; j < refSize; ++j) {
            long long delta = norm(B[j] - A[0]);
            if (verify(g1, g2, delta)) { same = true; break; }
        }
    }
    cout << (same ? "Same" : "Different") << "\n";
    return 0;
}
// Time: O(n log n k), Memory: O(n)
