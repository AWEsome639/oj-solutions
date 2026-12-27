#include <bits/stdc++.h>
// ASCII only comments

using namespace std;

// Function to compute ceil(a / 2) for big integers
string ceil_div2(const string& a) {
    string res = a;
    int n = res.size();
    int carry = 0;
    for (int i = 0; i < n; ++i) {
        int d = res[i] - '0' + carry * 10;
        res[i] = (d / 2) + '0';
        carry = d % 2;
    }
    // If there is a remainder, add 1 to the result
    if (carry) {
        // Add 1 to the result string
        int i = n - 1;
        while (i >= 0) {
            if (res[i] < '9') {
                res[i]++;
                break;
            } else {
                res[i] = '0';
                --i;
            }
        }
        if (i < 0) res = '1' + res;
    }
    // Remove leading zeros
    int pos = 0;
    while (pos < (int)res.size() - 1 && res[pos] == '0') ++pos;
    return res.substr(pos);
}

// Function to multiply two big integers represented as strings
string multiply(const string& a, const string& b) {
    int n = a.size(), m = b.size();
    vector<int> res(n + m, 0);
    for (int i = n - 1; i >= 0; --i) {
        for (int j = m - 1; j >= 0; --j) {
            int mul = (a[i] - '0') * (b[j] - '0');
            int sum = res[i + j + 1] + mul;
            res[i + j + 1] = sum % 10;
            res[i + j] += sum / 10;
        }
    }
    string s;
    int i = 0;
    while (i < (int)res.size() - 1 && res[i] == 0) ++i;
    for (; i < (int)res.size(); ++i) s += (res[i] + '0');
    return s;
}

// Function to compare two big integers represented as strings
int cmp(const string& a, const string& b) {
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    for (int i = 0; i < (int)a.size(); ++i) {
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    }
    return 0;
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        string m, n;
        cin >> m >> n;
        string m2 = ceil_div2(m);
        string n2 = ceil_div2(n);
        string ans1 = multiply(n, m2);
        string ans2 = multiply(m, n2);
        if (cmp(ans1, ans2) >= 0)
            cout << ans1 << '\n';
        else
            cout << ans2 << '\n';
    }
    return 0;
}
