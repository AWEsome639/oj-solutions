#include <bits/stdc++.h>
using namespace std;
string stripLeading(const string &s) {
    size_t i = 0;
    while (i + 1 < s.size() && s[i] == '0') ++i;
    return s.substr(i);
}
string addSmall(string s, int add) {
    int carry = add;
    for (int i = (int)s.size() - 1; i >= 0 && carry > 0; --i) {
        int v = (s[i] - '0') + carry;
        s[i] = char('0' + v % 10);
        carry = v / 10;
    }
    while (carry > 0) {
        s.insert(s.begin(), char('0' + carry % 10));
        carry /= 10;
    }
    return s;
}
string divSmall(const string &s, int d) {
    string q;
    q.reserve(s.size());
    long long rem = 0;
    for (char c : s) {
        rem = rem * 10 + (c - '0');
        int digit = (int)(rem / d);
        rem %= d;
        if (!q.empty() || digit != 0) q.push_back(char('0' + digit));
    }
    if (q.empty()) q = "0";
    return q;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    while (cin >> s) {
        if (s == "-1") break;
        s = stripLeading(s);
        if (s == "0") { cout << "0\n"; continue; }
        string t = addSmall(s, 8);
        cout << divSmall(t, 9) << '\n';
    }
    return 0;
}
