#include <bits/stdc++.h>
using namespace std;
static int charVal(char c) {
    if (c == 'm') return 1000;
    if (c == 'c') return 100;
    if (c == 'x') return 10;
    return 1;
}
static int decode(const string &s) {
    int total = 0;
    int i = 0, n = (int)s.size();
    while (i < n) {
        int mult = 1;
        if (s[i] >= '2' && s[i] <= '9') { mult = s[i] - '0'; ++i; }
        total += mult * charVal(s[i]);
        ++i;
    }
    return total;
}
static string encode(int v) {
    const char letters[4] = {'m', 'c', 'x', 'i'};
    const int vals[4] = {1000, 100, 10, 1};
    string res;
    for (int k = 0; k < 4; ++k) {
        int cnt = v / vals[k];
        v %= vals[k];
        if (cnt == 0) continue;
        if (cnt > 1) res.push_back((char)('0' + cnt));
        res.push_back(letters[k]);
    }
    return res;
}
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    string a, b, out;
    while (n--) {
        cin >> a >> b;
        int sum = decode(a) + decode(b);
        out += encode(sum);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
