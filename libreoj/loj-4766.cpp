#include <bits/stdc++.h>
using namespace std;

bool isPrimeDigit(int d) {
    return d == 2 || d == 3 || d == 5 || d == 7;
}

string decString(string s) {
    int i = (int)s.size() - 1;
    while (i >= 0 && s[i] == '0') { s[i] = '9'; i--; }
    if (i < 0) return "0";
    s[i]--;
    size_t pos = s.find_first_not_of('0');
    if (pos == string::npos) return "0";
    return s.substr(pos);
}

long long countLE(string x) {
    if (x == "0") return 0;
    int L = (int)x.size();
    long long ans = 0;
    for (int len = 1; len < L; len++) ans += 4LL * len;
    bool preValid = true;
    bool preUsed = false;
    for (int i = 0; i < L; i++) {
        int xi = x[i] - '0';
        int suffixLen = L - i - 1;
        if (preValid) {
            if (!preUsed) {
                int smallOnes = (1 < xi) ? 1 : 0;
                int smallPrimes = 0;
                for (int p = 2; p <= 7; p += 1) if (isPrimeDigit(p) && p < xi) smallPrimes++;
                if (suffixLen > 0) ans += (long long)smallOnes * 4LL * suffixLen;
                ans += smallPrimes;
            } else {
                if (xi > 1) ans += 1;
            }
        }
        if (xi == 1) {
            // ok
        } else if (isPrimeDigit(xi)) {
            if (preUsed) preValid = false;
            else preUsed = true;
        } else {
            preValid = false;
        }
    }
    if (preValid && preUsed) ans += 1;
    return ans;
}

int main() {
    string l, r;
    cin >> l >> r;
    long long ans = countLE(r) - countLE(decString(l));
    printf("%lld\n", ans);
    return 0;
}
// Time: O(|l|+|r|), Memory: O(|l|+|r|)
