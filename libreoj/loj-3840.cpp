#include <bits/stdc++.h>
using namespace std;

int n;
vector<string> a;

// smallest string C' > P built from C by appending digits; return C'
string extend(const string& P, const string& C) {
    int lp = (int)P.size(), lc = (int)C.size();
    if (lc > lp) return C;
    if (lc == lp) {
        if (C > P) return C;
        return C + "0";
    }
    // lc < lp
    string pref = P.substr(0, lc);
    if (C < pref) {
        return C + string(lp + 1 - lc, '0');
    }
    if (C > pref) {
        return C + string(lp - lc, '0');
    }
    // equal prefix: compare suffix
    string suf = P.substr(lc);
    // increment suf
    int i = (int)suf.size() - 1;
    while (i >= 0 && suf[i] == '9') { suf[i] = '0'; i--; }
    if (i < 0) {
        return C + string(lp + 1 - lc, '0');
    }
    suf[i]++;
    return C + suf;
}

int main() {
    scanf("%d", &n);
    a.resize(n);
    for (int i = 0; i < n; i++) {
        char buf[30];
        scanf("%s", buf);
        a[i] = buf;
    }
    long long ans = 0;
    for (int i = 1; i < n; i++) {
        string nxt = extend(a[i - 1], a[i]);
        ans += (int)nxt.size() - (int)a[i].size();
        a[i] = nxt;
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(total digits), Memory: O(total digits)
