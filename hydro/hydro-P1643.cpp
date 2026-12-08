// Luogu P1643 - Perfect Numbers (N-th palindrome strictly greater than X)
// X, N up to 10^10000 ; answer up to 10^20001 ; T <= 10
// Pure decimal-string arithmetic: rank the palindromes, add, unrank.
#include <bits/stdc++.h>
using namespace std;

// ---------- non-negative decimal big integers (strings, no leading zeros) ----------
static string norm(const string &s) {
    size_t i = 0;
    while (i + 1 < s.size() && s[i] == '0') ++i;
    string r = s.substr(i);
    return r.empty() ? string("0") : r;
}

static int cmp(const string &a, const string &b) {
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

static string addBig(const string &a, const string &b) {
    int i = (int)a.size() - 1, j = (int)b.size() - 1, carry = 0;
    string r;
    r.reserve(max(a.size(), b.size()) + 2);
    while (i >= 0 || j >= 0 || carry) {
        int s = carry;
        if (i >= 0) s += a[i--] - '0';
        if (j >= 0) s += b[j--] - '0';
        r.push_back((char)('0' + s % 10));
        carry = s / 10;
    }
    reverse(r.begin(), r.end());
    return norm(r);
}

// requires a >= b
static string subBig(const string &a, const string &b) {
    int i = (int)a.size() - 1, j = (int)b.size() - 1, borrow = 0;
    string r;
    r.reserve(a.size());
    while (i >= 0) {
        int s = (a[i] - '0') - borrow;
        if (j >= 0) s -= b[j--] - '0';
        if (s < 0) { s += 10; borrow = 1; } else borrow = 0;
        r.push_back((char)('0' + s));
        --i;
    }
    reverse(r.begin(), r.end());
    return norm(r);
}

// 10^k
static string pow10k(int k) {
    string r;
    r.reserve(k + 1);
    r.push_back('1');
    r.append(k, '0');
    return r;
}

// n * 10^k  (n small, < 10)
static string smallTimesPow10(int n, int k) {
    string r = to_string(n);
    r.append(k, '0');
    return r;
}

// c * 10^k with c as a two-digit literal like 11 -> "11" + k zeros
static string litTimesPow10(const char *lit, int k) {
    string r(lit);
    r.append(k, '0');
    return r;
}

static string mirror(const string &half, bool odd) {
    string r = half;
    string rev = half;
    reverse(rev.begin(), rev.end());
    if (odd) rev = rev.substr(1);
    r += rev;
    return r;
}

// number of positive palindromes p with p <= X
static string countLE(const string &Xraw) {
    string X = norm(Xraw);
    if (X == "0") return string("0");
    int m = (int)X.size();

    // palindromes with 1..m-1 digits
    string base = "0";
    int pm = m - 1;
    if (pm >= 1) {
        if (pm % 2 == 0) {
            int k = pm / 2;                 // 2*10^k - 2
            base = subBig(smallTimesPow10(2, k), "2");
        } else {
            int k = (pm - 1) / 2;           // 11*10^k - 2
            base = subBig(litTimesPow10("11", k), "2");
        }
    }

    // palindromes of exactly m digits that are <= X
    int h = (m + 1) / 2;
    string P = X.substr(0, h);           // leading digit is non-zero, so m digits
    string cand = mirror(P, (m % 2) == 1);
    string cnt = subBig(P, pow10k(h - 1));   // P - 10^(h-1) >= 0
    if (cmp(cand, X) <= 0) cnt = addBig(cnt, "1");

    return addBig(base, cnt);
}

// the R-th positive palindrome (R >= 1)
static string kthPalin(const string &R) {
    int D = (int)R.size();

    // j: half length; R <= 2*10^(D-1)-2  =>  longest length is 2(D-1)
    string t = (D == 1) ? string("0") : subBig(smallTimesPow10(2, D - 1), "2");
    int j;
    if (cmp(R, t) <= 0) j = D - 1;
    else j = D;

    bool odd;
    if (j <= 0) {
        odd = true;                      // only possible when R == 0, never reached
    } else {
        // odd lengths 2j-1 occupy ranks up to 11*10^(j-1)-2
        string endOdd = litTimesPow10("11", j - 1);
        odd = cmp(addBig(R, "2"), endOdd) <= 0;
    }

    string half;
    if (odd) half = addBig(subBig(R, pow10k(j - 1)), "1");   // R - 10^(j-1) + 1
    else     half = addBig(subBig(R, pow10k(j)), "1");       // R - 10^j + 1

    return mirror(half, odd);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    string X, N;
    while (T--) {
        cin >> X >> N;
        string r = countLE(X);
        string R = addBig(r, norm(N));
        if (R == "0") {                  // defensive: R >= 1 always holds for N >= 1
            cout << "1\n";
            continue;
        }
        cout << kthPalin(R) << '\n';
    }
    return 0;
}
