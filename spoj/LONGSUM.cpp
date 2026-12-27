#include <bits/stdc++.h>
using namespace std;

// Add two non-negative decimal integers given as strings (may have leading zeros).
static string addStrings(const string &a, const string &b) {
    int i = static_cast<int>(a.size()) - 1;
    int j = static_cast<int>(b.size()) - 1;
    int carry = 0;
    string res;
    res.reserve(max(a.size(), b.size()) + 1);
    while (i >= 0 || j >= 0 || carry != 0) {
        int s = carry;
        if (i >= 0) s += a[static_cast<size_t>(i)] - '0';
        if (j >= 0) s += b[static_cast<size_t>(j)] - '0';
        carry = s / 10;
        res.push_back(static_cast<char>('0' + (s % 10)));
        --i;
        --j;
    }
    reverse(res.begin(), res.end());
    return res;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    string out;
    for (int t = 0; t < T; ++t) {
        string a, b;
        if (!(cin >> a)) break;
        if (!(cin >> b)) break;
        string s = addStrings(a, b);
        // strip leading zeros
        size_t p = s.find_first_not_of('0');
        if (p == string::npos) s = "0";
        else s = s.substr(p);
        out += s;
        out += '\n';
    }
    cout << out;
    return 0;
}
