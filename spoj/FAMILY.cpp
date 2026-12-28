#include <bits/stdc++.h>
using namespace std;

struct BigInt {
    vector<long long> a; // base 1e9, least significant first
    static const long long BASE = 1000000000LL;
    BigInt() {}
    BigInt(long long v) {
        if (v == 0) a.push_back(0);
        while (v > 0) { a.push_back(v % BASE); v /= BASE; }
    }
    void trim() {
        while (a.size() > 1 && a.back() == 0) a.pop_back();
        if (a.empty()) a.push_back(0);
    }
    BigInt operator+(const BigInt& o) const {
        BigInt r;
        long long carry = 0;
        size_t n = max(a.size(), o.a.size());
        for (size_t i = 0; i < n || carry; ++i) {
            long long s = carry;
            if (i < a.size()) s += a[i];
            if (i < o.a.size()) s += o.a[i];
            r.a.push_back(s % BASE);
            carry = s / BASE;
        }
        r.trim();
        return r;
    }
    void mulSmall(long long m) {
        if (m == 0) { a.clear(); a.push_back(0); return; }
        long long carry = 0;
        for (size_t i = 0; i < a.size(); ++i) {
            long long cur = a[i] * m + carry;
            a[i] = cur % BASE;
            carry = cur / BASE;
        }
        while (carry) { a.push_back(carry % BASE); carry /= BASE; }
        trim();
    }
    string toString() const {
        if (a.empty()) return "0";
        string s = to_string(a.back());
        for (int i = (int)a.size() - 2; i >= 0; --i) {
            string t = to_string(a[i]);
            s += string(9 - t.size(), '0') + t;
        }
        return s;
    }
};

struct Val {
    BigInt num;
    int exp; // value = num / 2^exp
};

int n, k;
vector<int> p1, p2;
vector<vector<int>> memo; // -1 not computed, 0 computed
vector<Val> dp[305][305]; // actually we use 2D array of Val, but need to know if computed

Val cache[305][305];
bool done[305][305];

bool anc[305][305];

Val avg2(const Val& a, const Val& b) {
    int e = max(a.exp, b.exp);
    BigInt na = a.num, nb = b.num;
    for (int i = 0; i < e - a.exp; ++i) na.mulSmall(2);
    for (int i = 0; i < e - b.exp; ++i) nb.mulSmall(2);
    Val res;
    res.num = na + nb;
    res.exp = e + 1;
    return res;
}

Val getVal(int x, int y) {
    if (x == y) {
        Val v; v.num = BigInt(1); v.exp = 0; return v;
    }
    if (x > y) swap(x, y);
    if (done[x][y]) return cache[x][y];
    done[x][y] = true;
    Val res;
    bool xAncY = anc[x][y];
    bool yAncX = anc[y][x];
    if (xAncY) {
        // y is descendant of x: must expand y (its gene depends on x's coin via ancestry)
        Val a = getVal(x, p1[y]);
        Val b = getVal(x, p2[y]);
        res = avg2(a, b);
    } else if (yAncX) {
        Val a = getVal(p1[x], y);
        Val b = getVal(p2[x], y);
        res = avg2(a, b);
    } else {
        // neither is ancestor of the other: expanding either side is valid
        if (p1[x] == -1 && p1[y] == -1) {
            res.num = BigInt(0); res.exp = 0;
        } else if (p1[x] != -1) {
            Val a = getVal(p1[x], y);
            Val b = getVal(p2[x], y);
            res = avg2(a, b);
        } else {
            Val a = getVal(x, p1[y]);
            Val b = getVal(x, p2[y]);
            res = avg2(a, b);
        }
    }
    cache[x][y] = res;
    return res;
}

string formatPercent(const Val& v) {
    // value = v.num / 2^v.exp
    // percent = value * 100 = (v.num * 100 * 5^v.exp) / 10^v.exp
    BigInt M = v.num;
    M.mulSmall(100);
    for (int i = 0; i < v.exp; ++i) M.mulSmall(5);
    string s = M.toString();
    int exp = v.exp;
    string intPart, fracPart;
    if ((int)s.size() <= exp) {
        intPart = "0";
        fracPart = string(exp - s.size(), '0') + s;
    } else {
        intPart = s.substr(0, s.size() - exp);
        fracPart = s.substr(s.size() - exp);
    }
    // strip trailing zeros from fracPart
    while (!fracPart.empty() && fracPart.back() == '0') fracPart.pop_back();
    if (fracPart.empty()) return intPart + "%";
    else return intPart + "." + fracPart + "%";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        cin >> n >> k;
        p1.assign(n + 1, -1);
        p2.assign(n + 1, -1);
        for (int i = 0; i < k; ++i) {
            int c, a, b;
            cin >> c >> a >> b;
            p1[c] = a;
            p2[c] = b;
        }
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) {
                done[i][j] = false;
                anc[i][j] = false;
            }
        {
            vector<vector<int>> ch(n + 1);
            for (int c = 1; c <= n; ++c) if (p1[c] != -1) {
                ch[p1[c]].push_back(c);
                ch[p2[c]].push_back(c);
            }
            for (int st = 1; st <= n; ++st) {
                vector<int> stack;
                for (int v : ch[st]) { if (!anc[st][v]) { anc[st][v] = true; stack.push_back(v); } }
                while (!stack.empty()) {
                    int u = stack.back(); stack.pop_back();
                    for (int v : ch[u]) if (!anc[st][v]) { anc[st][v] = true; stack.push_back(v); }
                }
            }
        }
        int m;
        cin >> m;
        while (m--) {
            int x, y;
            cin >> x >> y;
            Val v = getVal(x, y);
            cout << formatPercent(v) << "\n";
        }
    }
    return 0;
}
