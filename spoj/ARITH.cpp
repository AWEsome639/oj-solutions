#include <bits/stdc++.h>
using namespace std;
static string addStr(const string &a, const string &b) {
    int i = (int)a.size() - 1, j = (int)b.size() - 1, carry = 0;
    string r;
    while (i >= 0 || j >= 0 || carry) {
        int s = carry;
        if (i >= 0) s += a[i--] - '0';
        if (j >= 0) s += b[j--] - '0';
        r.push_back(char('0' + s % 10));
        carry = s / 10;
    }
    reverse(r.begin(), r.end());
    return r;
}
static bool geqStr(const string &a, const string &b) {
    if (a.size() != b.size()) return a.size() > b.size();
    return a >= b;
}
static string subStr(const string &a, const string &b) {
    int i = (int)a.size() - 1, j = (int)b.size() - 1, borrow = 0;
    string r;
    while (i >= 0) {
        int s = (a[i] - '0') - borrow - (j >= 0 ? b[j] - '0' : 0);
        if (s < 0) { s += 10; borrow = 1; } else borrow = 0;
        r.push_back(char('0' + s));
        --i; --j;
    }
    while (r.size() > 1 && r.back() == '0') r.pop_back();
    reverse(r.begin(), r.end());
    return r;
}
static string mulDigit(const string &a, int d) {
    if (d == 0) return "0";
    int carry = 0;
    string r;
    for (int i = (int)a.size() - 1; i >= 0; --i) {
        int cur = (a[i] - '0') * d + carry;
        r.push_back(char('0' + cur % 10));
        carry = cur / 10;
    }
    while (carry) { r.push_back(char('0' + carry % 10)); carry /= 10; }
    reverse(r.begin(), r.end());
    return r;
}
static string mulStr(const string &a, const string &b) {
    if (a == "0" || b == "0") return "0";
    int n = a.size(), m = b.size();
    vector<int> res(n + m, 0);
    for (int i = n - 1; i >= 0; --i)
        for (int j = m - 1; j >= 0; --j)
            res[i + j + 1] += (a[i] - '0') * (b[j] - '0');
    for (int k = n + m - 1; k > 0; --k) {
        res[k - 1] += res[k] / 10;
        res[k] %= 10;
    }
    string r;
    int p = 0;
    while (p < n + m - 1 && res[p] == 0) ++p;
    for (; p < n + m; ++p) r.push_back(char('0' + res[p]));
    return r;
}
static string spaces(int n) { return n > 0 ? string(n, ' ') : string(); }
static string rightAlign(const string &s, int W) { return spaces(W - (int)s.size()) + s; }
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    out.reserve(1 << 20);
    while (T--) {
        string expr;
        cin >> expr;
        size_t pos = expr.find_first_of("+-*", 1);
        string A = expr.substr(0, pos);
        char op = expr[pos];
        string B = expr.substr(pos + 1);
        string R;
        if (op == '+') R = addStr(A, B);
        else if (op == '-') R = subStr(A, B);
        else R = mulStr(A, B);
        if (op != '*') {
            int W = max({(int)A.size(), (int)B.size() + 1, (int)R.size()});
            int barLen = max((int)B.size() + 1, (int)R.size());
            int barStart = W - barLen;
            out += rightAlign(A, W) + "\n";
            out += rightAlign(string(1, op) + B, W) + "\n";
            out += spaces(barStart) + string(W - barStart, '-') + "\n";
            out += rightAlign(R, W) + "\n\n";
        } else {
            int n = A.size(), m = B.size();
            vector<string> parts;
            int W = max({n, m + 1, (int)R.size()});
            for (int k = 0; k < m; ++k) {
                int digit = B[m - 1 - k] - '0';
                string P = mulDigit(A, digit);
                parts.push_back(P);
                W = max(W, k + (int)P.size());
            }
            int bar1Len = max(m + 1, (int)parts[0].size());
            int bar1Start = W - bar1Len;
            out += rightAlign(A, W) + "\n";
            out += rightAlign(string("*") + B, W) + "\n";
            out += spaces(bar1Start) + string(W - bar1Start, '-') + "\n";
            int bar2Start = W - (int)R.size();
            for (int k = 0; k < m; ++k) {
                int start = W - k - (int)parts[k].size();
                out += spaces(start) + parts[k] + "\n";
                if (m > 1) bar2Start = min(bar2Start, start);
            }
            if (m > 1) {
                out += spaces(bar2Start) + string(W - bar2Start, '-') + "\n";
                out += rightAlign(R, W) + "\n";
            }
            out += "\n";
        }
        if (out.size() >= (1u << 20)) {
            fwrite(out.data(), 1, out.size(), stdout);
            out.clear();
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
