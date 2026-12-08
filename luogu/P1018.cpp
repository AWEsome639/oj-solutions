// luogu-P1018 [NOIP 2000 提高组] 乘积最大
// 标准头，无 bits/stdc++.h（RULES 第 9 条）
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct Big {
    static const unsigned int BASE = 1000000000u;
    vector<unsigned int> d; // little endian, base 1e9

    Big() {}
    explicit Big(const string &s) {
        d.clear();
        for (int i = (int)s.size(); i > 0; i -= 9) {
            int st = max(0, i - 9);
            unsigned int v = 0;
            for (int k = st; k < i; ++k) v = v * 10u + (unsigned int)(s[k] - '0');
            d.push_back(v);
        }
        trim();
    }
    void trim() {
        while (!d.empty() && d.back() == 0) d.pop_back();
    }
    bool isZero() const { return d.empty(); }
};

Big multiply(const Big &a, const Big &b) {
    Big r;
    if (a.isZero() || b.isZero()) { return r; } // 0 -> empty
    r.d.assign(a.d.size() + b.d.size(), 0);
    for (size_t i = 0; i < a.d.size(); ++i) {
        unsigned long long carry = 0;
        for (size_t j = 0; j < b.d.size(); ++j) {
            unsigned long long cur = (unsigned long long)r.d[i + j]
                                   + (unsigned long long)a.d[i] * b.d[j] + carry;
            r.d[i + j] = (unsigned int)(cur % Big::BASE);
            carry = cur / Big::BASE;
        }
        size_t k = i + b.d.size();
        while (carry) {
            unsigned long long cur = (unsigned long long)r.d[k] + carry;
            r.d[k] = (unsigned int)(cur % Big::BASE);
            carry = cur / Big::BASE;
            ++k;
        }
    }
    r.trim();
    return r;
}

int compare(const Big &a, const Big &b) {
    if (a.d.size() != b.d.size()) return a.d.size() < b.d.size() ? -1 : 1;
    for (int i = (int)a.d.size() - 1; i >= 0; --i) {
        if (a.d[i] != b.d[i]) return a.d[i] < b.d[i] ? -1 : 1;
    }
    return 0;
}

Big maxBig(const Big &a, const Big &b) { return compare(a, b) >= 0 ? a : b; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    if (!(cin >> N >> K)) return 0;
    string s;
    cin >> s;
    if ((int)s.size() < N) return 0;

    // dp[i][j] : 前 i 个字符（0..i-1）分成 j 段的最大乘积
    int maxParts = K + 1;
    vector<vector<Big>> dp(N + 1, vector<Big>(maxParts + 1));

    for (int i = 1; i <= N; ++i) {
        dp[i][1] = Big(s.substr(0, i));
    }
    for (int j = 2; j <= maxParts; ++j) {
        for (int i = j; i <= N; ++i) {
            bool has = false;
            Big best;
            // t 必须 >= j-1（前 t 个字符分成 j-1 份），且最后一段为 s[t..i-1]
            for (int t = j - 1; t <= i - 1; ++t) {
                Big piece(s.substr(t, i - t));
                Big cand = multiply(dp[t][j - 1], piece);
                if (!has) { best = cand; has = true; }
                else { best = maxBig(best, cand); }
            }
            if (has) dp[i][j] = best;
        }
    }

    const Big &ans = dp[N][maxParts];
    if (ans.isZero()) {
        cout << 0 << "\n";
    } else {
        cout << ans.d.back();
        for (int i = (int)ans.d.size() - 2; i >= 0; --i) {
            cout.width(9);
            cout.fill('0');
            cout << ans.d[i];
        }
        cout << "\n";
    }
    return 0;
}
