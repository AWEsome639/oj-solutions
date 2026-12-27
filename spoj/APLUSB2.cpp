#include <bits/stdc++.h>
using namespace std;

static void norm(const string &s, int &sign, string &mag) {
    int i = 0;
    sign = 1;
    if (i < (int)s.size() && (s[i] == '-' || s[i] == '+')) {
        if (s[i] == '-') sign = -1;
        ++i;
    }
    while (i < (int)s.size() && s[i] == '0') ++i;
    if (i == (int)s.size()) { mag = "0"; sign = 1; return; }
    mag = s.substr(i);
}

static int cmpMag(const string &a, const string &b) {
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    if (a == b) return 0;
    return a < b ? -1 : 1;
}

static string addMag(const string &a, const string &b) {
    string r;
    int i = (int)a.size() - 1, j = (int)b.size() - 1, carry = 0;
    while (i >= 0 || j >= 0 || carry) {
        int v = carry;
        if (i >= 0) v += a[i--] - '0';
        if (j >= 0) v += b[j--] - '0';
        r.push_back(char('0' + v % 10));
        carry = v / 10;
    }
    reverse(r.begin(), r.end());
    return r;
}

// assumes |a| >= |b|
static string subMag(const string &a, const string &b) {
    string r;
    int i = (int)a.size() - 1, j = (int)b.size() - 1, borrow = 0;
    while (i >= 0) {
        int v = (a[i] - '0') - borrow - (j >= 0 ? b[j] - '0' : 0);
        if (v < 0) { v += 10; borrow = 1; } else borrow = 0;
        r.push_back(char('0' + v));
        --i; --j;
    }
    while (r.size() > 1 && r.back() == '0') r.pop_back();
    reverse(r.begin(), r.end());
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string A, B;
    while (cin >> A >> B) {
        int sa, sb;
        string a, b;
        norm(A, sa, a);
        norm(B, sb, b);
        if (sa == sb) {
            string s = addMag(a, b);
            if (s == "0") cout << "0\n";
            else if (sa < 0) cout << '-' << s << '\n';
            else cout << s << '\n';
        } else {
            int c = cmpMag(a, b);
            if (c == 0) { cout << "0\n"; continue; }
            if (c > 0) {
                string s = subMag(a, b);
                if (sa < 0) cout << '-' << s << '\n';
                else cout << s << '\n';
            } else {
                string s = subMag(b, a);
                if (sb < 0) cout << '-' << s << '\n';
                else cout << s << '\n';
            }
        }
    }
    return 0;
}
