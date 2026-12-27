#include <bits/stdc++.h>
using namespace std;

// Build the KMP failure function for pattern "pat".
static vector<int> buildFailure(const string &pat) {
    int m = (int)pat.size();
    vector<int> fail(m + 1, 0);
    fail[0] = 0;
    if (m > 0) fail[1] = 0;
    int k = 0;
    for (int i = 1; i < m; ++i) {
        char c = pat[i];
        while (k > 0 && pat[k] != c) k = fail[k];
        if (pat[k] == c) ++k;
        fail[i + 1] = k;
    }
    return fail;
}

// Returns true if "pat" occurs in "txt" (KMP, O(n + m)).
static bool kmpSearch(const string &txt, const string &pat) {
    int n = (int)txt.size();
    int m = (int)pat.size();
    if (m == 0) return true;
    if (m > n) return false;
    vector<int> fail = buildFailure(pat);
    int k = 0;
    for (int i = 0; i < n; ++i) {
        char c = txt[i];
        while (k > 0 && pat[k] != c) k = fail[k];
        if (pat[k] == c) ++k;
        if (k == m) return true;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    while (T-- > 0) {
        string p, q;
        if (!(cin >> p)) break;
        if (!(cin >> q)) break;
        bool ok = false;
        if (p.size() == q.size() && !p.empty()) {
            string doubled = p + p;
            ok = kmpSearch(doubled, q);
        }
        cout << (ok ? "Si" : "No") << "\n";
    }
    return 0;
}
