#include <bits/stdc++.h>
using namespace std;

// Big integer class for base 10^9
struct BigInt {
    static const int BASE = 1000000000;
    static const int WIDTH = 9;
    vector<int> s;

    BigInt(long long num = 0) { *this = num; }
    BigInt& operator = (long long num) {
        s.clear();
        do {
            s.push_back(num % BASE);
            num /= BASE;
        } while (num > 0);
        return *this;
    }
    BigInt& operator += (const BigInt& b) {
        int i = 0, g = 0;
        while (i < s.size() || i < b.s.size() || g) {
            if (i == s.size()) s.push_back(0);
            s[i] += g + (i < b.s.size() ? b.s[i] : 0);
            g = s[i] >= BASE;
            if (g) s[i] -= BASE;
            ++i;
        }
        return *this;
    }
    friend BigInt operator + (BigInt a, const BigInt& b) { return a += b; }
    friend ostream& operator << (ostream& out, const BigInt& x) {
        if (x.s.empty()) { out << 0; return out; }
        out << x.s.back();
        for (int i = (int)x.s.size() - 2; i >= 0; --i)
            out << setw(WIDTH) << setfill('0') << x.s[i];
        return out;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<string> board(n);
    for (int i = 0; i < n; ++i) {
        string row;
        while ((int)row.size() < n) {
            string tok;
            cin >> tok;
            for (char ch : tok) if (ch >= '0' && ch <= '9') row.push_back(ch);
        }
        board[i] = row;
    }
    vector<vector<unsigned long long> > dp(n, vector<unsigned long long>(n, 0));
    dp[0][0] = 1;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (dp[i][j] == 0 || board[i][j] == '0') continue;
            int d = board[i][j] - '0';
            if (j + d < n) dp[i][j + d] += dp[i][j];
            if (i + d < n) dp[i + d][j] += dp[i][j];
        }
    }
    cout << dp[n - 1][n - 1];
    return 0;
}
