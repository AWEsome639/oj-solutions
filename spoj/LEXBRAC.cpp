#include <bits/stdc++.h>
using namespace std;

struct BigInt {
    static const int BASE = 1000000000;
    vector<int> a;
    BigInt() : a(1, 0) {}
    BigInt(long long x) {
        if (x == 0) { a.push_back(0); return; }
        while (x > 0) { a.push_back(x % BASE); x /= BASE; }
    }
    void trim() {
        while (a.size() > 1 && a.back() == 0) a.pop_back();
    }
    bool isZero() const { return a.size() == 1 && a[0] == 0; }
    void setZero() { a.assign(1, 0); }
    void setOne() { a.assign(1, 1); }
    int compare(const BigInt& o) const {
        if (a.size() != o.a.size()) return a.size() < o.a.size() ? -1 : 1;
        for (int i = (int)a.size() - 1; i >= 0; --i) {
            if (a[i] != o.a[i]) return a[i] < o.a[i] ? -1 : 1;
        }
        return 0;
    }
    bool operator<(const BigInt& o) const { return compare(o) < 0; }
    bool operator>(const BigInt& o) const { return compare(o) > 0; }
    bool operator==(const BigInt& o) const { return compare(o) == 0; }
    bool operator<=(const BigInt& o) const { return compare(o) <= 0; }
    bool operator>=(const BigInt& o) const { return compare(o) >= 0; }
    BigInt operator+(const BigInt& o) const {
        BigInt r;
        r.a.assign(max(a.size(), o.a.size()) + 1, 0);
        int carry = 0;
        for (size_t i = 0; i < r.a.size(); ++i) {
            long long s = carry;
            if (i < a.size()) s += a[i];
            if (i < o.a.size()) s += o.a[i];
            r.a[i] = (int)(s % BASE);
            carry = (int)(s / BASE);
        }
        r.trim();
        return r;
    }
    BigInt operator-(const BigInt& o) const {
        BigInt r;
        r.a.assign(a.size(), 0);
        int borrow = 0;
        for (size_t i = 0; i < a.size(); ++i) {
            long long s = a[i] - borrow;
            if (i < o.a.size()) s -= o.a[i];
            if (s < 0) { s += BASE; borrow = 1; }
            else borrow = 0;
            r.a[i] = (int)s;
        }
        r.trim();
        return r;
    }
    BigInt operator*(int m) const {
        if (m == 0) return BigInt(0);
        BigInt r;
        r.a.assign(a.size() + 1, 0);
        long long carry = 0;
        for (size_t i = 0; i < a.size(); ++i) {
            long long s = (long long)a[i] * m + carry;
            r.a[i] = (int)(s % BASE);
            carry = s / BASE;
        }
        r.a[a.size()] = (int)carry;
        r.trim();
        return r;
    }
    void parse(const string& s) {
        a.clear();
        for (int i = (int)s.size(); i > 0; i -= 9) {
            int start = max(0, i - 9);
            a.push_back(stoi(s.substr(start, i - start)));
        }
        if (a.empty()) a.push_back(0);
        trim();
    }
    string toString() const {
        stringstream ss;
        ss << a.back();
        for (int i = (int)a.size() - 2; i >= 0; --i) {
            ss << setw(9) << setfill('0') << a[i];
        }
        return ss.str();
    }
};

BigInt C[251][251];
BigInt p2[126];

void precompute() {
    for (int i = 0; i <= 250; ++i) {
        C[i][0] = BigInt(1);
        C[i][i] = BigInt(1);
        for (int j = 1; j < i; ++j) {
            C[i][j] = C[i-1][j-1] + C[i-1][j];
        }
    }
    p2[0] = BigInt(1);
    for (int i = 1; i <= 125; ++i) {
        p2[i] = p2[i-1] * 2;
    }
}

BigInt ways(int R, int d) {
    if (d < 0 || d > R) return BigInt(0);
    if ((R - d) % 2 != 0) return BigInt(0);
    int u = (R - d) / 2;
    int downs = u + d;
    BigInt res;
    if (u <= R) res = C[R][u];
    else res = BigInt(0);
    if (downs + 1 <= R) {
        res = res - C[R][downs + 1];
    }
    for (int i = 0; i < u; ++i) res = res * 2;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    precompute();
    int n;
    string kstr;
    cin >> n >> kstr;
    BigInt k;
    k.parse(kstr);
    string ans;
    vector<char> st;
    int depth = 0;
    for (int pos = 0; pos < n; ++pos) {
        int R = n - pos - 1;
        char cand[4] = {'(', ')', '[', ']'};
        for (int ci = 0; ci < 4; ++ci) {
            char c = cand[ci];
            int d2;
            bool legal = true;
            if (c == '(') {
                d2 = depth + 1;
            } else if (c == '[') {
                d2 = depth + 1;
            } else if (c == ')') {
                if (st.empty() || st.back() != ')') legal = false;
                else d2 = depth - 1;
            } else { // ']'
                if (st.empty() || st.back() != ']') legal = false;
                else d2 = depth - 1;
            }
            if (!legal) continue;
            BigInt cnt = ways(R, d2);
            if (k > cnt) {
                k = k - cnt;
            } else {
                ans.push_back(c);
                if (c == '(') {
                    st.push_back(')');
                    depth++;
                } else if (c == '[') {
                    st.push_back(']');
                    depth++;
                } else {
                    st.pop_back();
                    depth--;
                }
                break;
            }
        }
    }
    cout << ans << "\n";
    return 0;
}
