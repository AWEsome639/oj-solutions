#include <cstdio>
#include <cstring>
#include <string>
#include <algorithm>

using namespace std;

/* "Handsome": any two adjacent digits have different parity. For n (up to
   1000 digits) only two candidates matter: the largest Handsome <= n and
   the smallest Handsome >= n. Both are built greedily by keeping the
   longest possible prefix of n, moving one digit where the pattern
   breaks and filling the rest with the extreme alternating digits.
   Out of range falls back to 9898.. with one digit less or 1010.. with
   one digit more; the two distances are compared as big integers. */

static bool alternating(const string &s) {
    for (size_t i = 1; i < s.size(); ++i)
        if (((s[i] - '0') & 1) == ((s[i - 1] - '0') & 1)) return false;
    return true;
}

static string upSameLen(const string &n) {
    int L = (int)n.size();
    int p = L;
    for (int i = 1; i < L; ++i)
        if (((n[i] - '0') & 1) == ((n[i - 1] - '0') & 1)) { p = i; break; }
    for (int i = p; i >= 0; --i) {
        int prev = (i > 0) ? (n[i - 1] - '0') : -1;
        for (int d = (n[i] - '0') + 1; d <= 9; ++d) {
            if (prev >= 0 && ((d & 1) == (prev & 1))) continue;
            string s = n.substr(0, i);
            s.push_back((char)('0' + d));
            int cur = d;
            while ((int)s.size() < L) {
                int nd = (cur & 1) ? 0 : 1;
                s.push_back((char)('0' + nd));
                cur = nd;
            }
            return s;
        }
    }
    return "";
}

static string downSameLen(const string &n) {
    int L = (int)n.size();
    int p = L;
    for (int i = 1; i < L; ++i)
        if (((n[i] - '0') & 1) == ((n[i - 1] - '0') & 1)) { p = i; break; }
    for (int i = p; i >= 0; --i) {
        int prev = (i > 0) ? (n[i - 1] - '0') : -1;
        for (int d = (n[i] - '0') - 1; d >= 0; --d) {
            if (i == 0 && d == 0) continue;
            if (prev >= 0 && ((d & 1) == (prev & 1))) continue;
            string s = n.substr(0, i);
            s.push_back((char)('0' + d));
            int cur = d;
            while ((int)s.size() < L) {
                int nd = (cur & 1) ? 8 : 9;
                s.push_back((char)('0' + nd));
                cur = nd;
            }
            return s;
        }
    }
    return "";
}

static string largestHandsome(int len) {          /* largest with len digits: 9898... */
    string s;
    int cur = 9;
    while ((int)s.size() < len) { s.push_back((char)('0' + cur)); cur = (cur & 1) ? 8 : 9; }
    return s;
}

static string smallestHandsome(int len) {         /* smallest with len digits: 1010... */
    string s = "1";
    int cur = 1;
    while ((int)s.size() < len) { cur = (cur & 1) ? 0 : 1; s.push_back((char)('0' + cur)); }
    return s;
}

static int cmpBig(const string &a, const string &b) {
    string x = a, y = b;
    while (x.size() > 1 && x[0] == '0') x.erase(x.begin());
    while (y.size() > 1 && y[0] == '0') y.erase(y.begin());
    if (x.size() != y.size()) return x.size() < y.size() ? -1 : 1;
    if (x == y) return 0;
    return x < y ? -1 : 1;
}

/* a - b (requires a >= b), decimal string out */
static string subBig(const string &a, const string &b) {
    string res;
    int i = (int)a.size() - 1, j = (int)b.size() - 1, borrow = 0;
    while (i >= 0) {
        int d = (a[i] - '0') - borrow - (j >= 0 ? (b[j] - '0') : 0);
        if (d < 0) { d += 10; borrow = 1; } else borrow = 0;
        res.push_back((char)('0' + d));
        --i; --j;
    }
    reverse(res.begin(), res.end());
    size_t k = 0;
    while (k + 1 < res.size() && res[k] == '0') ++k;
    return res.substr(k);
}

int main() {
    char buf[1200];
    scanf("%s", buf);
    string n(buf);
    if (n.size() == 1) { printf("%s\n", n.c_str()); return 0; }
    if (alternating(n)) { printf("%s\n", n.c_str()); return 0; }

    string down = downSameLen(n);
    string up = upSameLen(n);
    if (down.empty()) down = largestHandsome((int)n.size() - 1);
    if (up.empty()) up = smallestHandsome((int)n.size() + 1);

    string dd = subBig(n, down);
    string du = subBig(up, n);
    int c = cmpBig(dd, du);
    if (c < 0) printf("%s\n", down.c_str());
    else if (c > 0) printf("%s\n", up.c_str());
    else printf("%s %s\n", down.c_str(), up.c_str());
    return 0;
}
