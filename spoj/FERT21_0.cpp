#include <bits/stdc++.h>
using namespace std;

int main() {
    // pow5[k] = decimal digits of 5^k, most significant digit first
    const int MAXK = 1005;
    vector<string> pow5(MAXK);
    vector<int> dig(1, 1); // little-endian digits, starts at 5^0 = 1
    for (int k = 0; k < MAXK; ++k) {
        string s;
        s.reserve(dig.size());
        for (int i = (int)dig.size() - 1; i >= 0; --i) s.push_back((char)('0' + dig[i]));
        pow5[k] = s;
        int carry = 0;
        for (size_t i = 0; i < dig.size(); ++i) {
            int v = dig[i] * 5 + carry;
            dig[i] = v % 10;
            carry = v / 10;
        }
        while (carry > 0) { dig.push_back(carry % 10); carry /= 10; }
    }

    int T;
    if (!(cin >> T)) return 0;
    string out;
    out.reserve((size_t)T * 1100);
    for (int tc = 0; tc < T; ++tc) {
        int n;
        cin >> n;
        if (n <= 0) { out += "0\n"; continue; }
        if (n == 1) { out += "1\n"; continue; }
        // answer = 1 / 2^(n-1) = 5^(n-1) / 10^(n-1)
        const string &p = pow5[n - 1];
        int frac = n - 1;
        out += "0.";
        for (int i = (int)p.size(); i < frac; ++i) out.push_back('0');
        out += p;
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
