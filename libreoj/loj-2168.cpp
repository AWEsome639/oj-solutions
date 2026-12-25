#include <bits/stdc++.h>
using namespace std;

// LOJ 2168 / POI 2011 Round 3 "Periodicity"
// Given string s over uppercase letters (n <= 2e5), construct the
// lexicographically smallest binary string x of the same length with
// Per(x) = Per(s), where p (1 <= p < n) is a period iff x_i = x_{i+p} for all
// valid i.  Equivalently, border lengths (n-p) of x and s must be identical.
//
// Recursive construction (public editorial: Itst / luogu P3526):
// Let solve(s) return such a binary string for s (always exists).
// 1) All characters of s are equal -> every p is a period; '0'*n is optimal.
// 2) s has no nonempty border (longest border 0, minimal period n) ->
//    '0'*(n-1) + '1' has no border and is the lexicographically smallest
//    binary string with an empty border set.
// 3) Let len = n - (longest border) be the shortest period. If 2*len <= n:
//    write n = q*len + rem (rem < len).  By periodicity s is a prefix of
//    (its first len chars) repeated forever, so the border structure is
//    determined by T = s[0 .. len+rem-1].  Solve B=solve(T) (|B|=len+rem),
//    then answer = B[0..len-1] repeated q times followed by B[0..rem-1].
// 4) Otherwise 2*len > n: let a = n - len = longest border length, and
//    x = n - 2a = 2len - n > 0.  Then s = A X A with A = prefix length a.
//    Recursively B=solve(A).  Candidate B + '0'*x + B.  If its longest border
//    is exactly a, it is optimal.  Otherwise (a longer border appears) flip
//    the last character of the middle block to '1': B + '0'*(x-1) + '1' + B,
//    which is proven to restore exactly border a and is lexicographically
//    minimal.  Length a < n/2 so recursion shrinks geometrically.
// Total time O(n) amortized (prefix functions at geometrically shrinking sizes).
static int longestBorder(const string &s) {
    int m = (int)s.size();
    if (m <= 1) return 0;
    // KMP prefix function, only need final value pi[m-1].
    static vector<int> pi;
    pi.assign(m, 0);
    for (int i = 1; i < m; ++i) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) ++j;
        pi[i] = j;
    }
    return pi[m - 1];
}

static string solveStr(const string &s) {
    int n = (int)s.size();
    if (n == 1) return "0";
    bool same = true;
    for (int i = 1; i < n; ++i) if (s[i] != s[0]) { same = false; break; }
    if (same) return string(n, '0');
    int lb = longestBorder(s);
    if (lb == 0) {
        return string(n - 1, '0') + '1';
    }
    int len = n - lb;
    if (2 * len <= n) {
        int q = n / len, rem = n % len;
        string T = s.substr(0, len + rem);
        string B = solveStr(T);
        string ans;
        ans.reserve(n);
        for (int i = 0; i < q; ++i) ans.append(B, 0, len);
        if (rem > 0) ans.append(B, 0, rem);
        return ans;
    } else {
        int a = lb;          // n - len, longest border length, a < n/2
        int x = n - 2 * a;   // 2*len - n > 0
        string A = s.substr(0, a);
        string B = solveStr(A);
        string Y(x, '0');
        if (longestBorder(B + Y + B) == a) return B + Y + B;
        Y[x - 1] = '1';
        return B + Y + B;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int k;
    if (!(cin >> k)) return 0;
    while (k--) {
        string s;
        cin >> s;
        cout << solveStr(s) << '\n';
    }
    return 0;
}
