#include <bits/stdc++.h>
using namespace std;
static string div5(const string &s, int &rem) {
    string q;
    q.reserve(s.size());
    int r = 0;
    for (char ch : s) {
        int cur = r * 10 + (ch - '0');
        int d = cur / 5;
        r = cur % 5;
        if (!q.empty() || d != 0) q.push_back(char('0' + d));
    }
    if (q.empty()) q = "0";
    rem = r;
    return q;
}
static int pow2mod10(const string &q) {
    if (q == "0") return 1;
    int last = (q[q.size() - 1] - '0') % 4;
    if (q.size() >= 2) last = ((q[q.size() - 2] - '0') * 10 + (q[q.size() - 1] - '0')) % 4;
    static const int t[4] = {6, 2, 4, 8};
    return t[last];
}
static int lastNonZero(string n) {
    static const int small[5] = {1, 1, 2, 6, 4};
    int ans = 1;
    while (n != "0") {
        int r;
        string q = div5(n, r);
        ans = ans * small[r] % 10;
        ans = ans * pow2mod10(q) % 10;
        n = q;
    }
    return ans;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    string s;
    string out;
    while (cin >> s) {
        out += char('0' + lastNonZero(s));
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
