#include <bits/stdc++.h>
using namespace std;

// Add two decimal strings, return result as string
string add(const string &a, const string &b) {
    string res;
    int carry = 0, i = (int)a.size()-1, j = (int)b.size()-1;
    while(i >= 0 || j >= 0 || carry) {
        int x = (i >= 0 ? a[i--]-'0' : 0);
        int y = (j >= 0 ? b[j--]-'0' : 0);
        int s = x + y + carry;
        res.push_back('0' + (s % 10));
        carry = s / 10;
    }
    reverse(res.begin(), res.end());
    return res;
}

// Compare two decimal strings numerically
// Return -1 if a < b, 0 if a == b, 1 if a > b
int cmp(const string &a, const string &b) {
    if(a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    for(size_t i = 0; i < a.size(); ++i) {
        if(a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    }
    return 0;
}

// Count number of Fibonacci numbers <= x in precomputed fibs
int countLE(const vector<string> &fibs, const string &x) {
    int l = 0, r = (int)fibs.size()-1, ans = -1;
    while(l <= r) {
        int m = (l + r) / 2;
        int c = cmp(fibs[m], x);
        if(c <= 0) {
            ans = m;
            l = m + 1;
        } else {
            r = m - 1;
        }
    }
    return ans + 1;
}

// Count number of Fibonacci numbers < x in precomputed fibs
int countLT(const vector<string> &fibs, const string &x) {
    int l = 0, r = (int)fibs.size()-1, ans = -1;
    while(l <= r) {
        int m = (l + r) / 2;
        int c = cmp(fibs[m], x);
        if(c < 0) {
            ans = m;
            l = m + 1;
        } else {
            r = m - 1;
        }
    }
    return ans + 1;
}

int main() {
    // Precompute Fibonacci numbers as decimal strings
    vector<string> fibs;
    fibs.push_back("1"); // f1
    fibs.push_back("2"); // f2
    while(true) {
        string nxt = add(fibs[fibs.size()-1], fibs[fibs.size()-2]);
        if(nxt.size() > 105) break;
        fibs.push_back(nxt);
    }
    string a, b;
    while(cin >> a >> b) {
        if(a == "0" && b == "0") break;
        int ans = countLE(fibs, b) - countLT(fibs, a);
        cout << ans << '\n';
    }
    return 0;
}
