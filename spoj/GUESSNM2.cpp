#include <bits/stdc++.h>
using namespace std;

string expr;

long long eval(const string &s, int &pos, const long long val[]) {
    if (s[pos] == '(') {
        pos++;
        long long a = eval(s, pos, val);
        char op = s[pos++];
        long long b = eval(s, pos, val);
        pos++; // ')'
        if (op == '+') return a + b;
        if (op == '-') return a - b;
        return a * b;
    }
    char c = s[pos++];
    return val[c - 'a'];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    while (cin >> n) {
        long long m;
        if (n == 0) { cin >> m; break; }
        vector<long long> v(n);
        for (int i = 0; i < n; i++) cin >> v[i];
        cin >> m;
        cin >> expr;
        vector<char> letters;
        for (char c : expr)
            if (isalpha((unsigned char)c) &&
                find(letters.begin(), letters.end(), c) == letters.end())
                letters.push_back(c);
        sort(v.begin(), v.end());
        bool ok = false;
        do {
            long long val[26];
            for (int i = 0; i < n; i++) val[letters[i] - 'a'] = v[i];
            int pos = 0;
            if (eval(expr, pos, val) == m) { ok = true; break; }
        } while (next_permutation(v.begin(), v.end()));
        cout << (ok ? "YES" : "NO") << "\n";
    }
    return 0;
}
