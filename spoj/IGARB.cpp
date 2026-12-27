#include <bits/stdc++.h>
using namespace std;

static string norm(string s) {
    size_t i = 0;
    while (i + 1 < s.size() && s[i] == '0') ++i;
    return s.substr(i);
}
static int cmpNum(const string &a, const string &b) {
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    if (a == b) return 0;
    return a < b ? -1 : 1;
}
static string mul7(const string &a) {
    string r(a.size(), '0');
    int carry = 0;
    for (int i = (int)a.size() - 1; i >= 0; --i) {
        int v = (a[i] - '0') * 7 + carry;
        r[i] = char('0' + v % 10);
        carry = v / 10;
    }
    while (carry) {
        r.insert(r.begin(), char('0' + carry % 10));
        carry /= 10;
    }
    return r;
}
static string subNum(const string &a, const string &b) {
    string r;
    int i = (int)a.size() - 1, j = (int)b.size() - 1, borrow = 0;
    while (i >= 0) {
        int v = (a[i] - '0') - borrow - (j >= 0 ? b[j] - '0' : 0);
        if (v < 0) { v += 10; borrow = 1; } else borrow = 0;
        r.push_back(char('0' + v));
        --i; --j;
    }
    reverse(r.begin(), r.end());
    return norm(r);
}
static string div7(const string &a, int &rem) {
    string q;
    int cur = 0;
    for (char c : a) {
        cur = cur * 10 + (c - '0');
        q.push_back(char('0' + cur / 7));
        cur %= 7;
    }
    rem = cur;
    return norm(q);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int MAXD = 300;
    vector<string> pow7(MAXD + 1);
    pow7[0] = "1";
    for (int i = 1; i <= MAXD; ++i) pow7[i] = mul7(pow7[i - 1]);
    const string first_digits = "125689";
    const string all_digits = "0125689";
    char rot[10] = {0};
    rot[0] = '0'; rot[1] = '1'; rot[2] = '2'; rot[5] = '5';
    rot[6] = '9'; rot[8] = '8'; rot[9] = '6';

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        string ks;
        cin >> ks;
        string K = norm(ks);
        int d = 1;
        while (cmpNum(pow7[d], K) <= 0) ++d;  // need 7^d > K
        string p = subNum(K, pow7[d - 1]);    // 0-based index among d-digit valid numbers
        vector<int> rest(d - 1);
        for (int i = d - 2; i >= 0; --i) {
            int rem;
            p = div7(p, rem);
            rest[i] = rem;
        }
        int first_idx = stoi(p);
        string actual;
        actual.reserve(d);
        actual.push_back(first_digits[first_idx]);
        for (int i = 0; i < d - 1; ++i) actual.push_back(all_digits[rest[i]]);
        string out;
        out.reserve(d);
        for (int i = d - 1; i >= 0; --i) out.push_back(rot[actual[i] - '0']);
        cout << out << '\n';
    }
    return 0;
}
