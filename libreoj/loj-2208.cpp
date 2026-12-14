#include <bits/stdc++.h>
using namespace std;

// wildcard match: pat segments split by '*' must occur in lit in order.
// leading segment must align at start, trailing segment at end.
bool wildcardMatch(const string &pat, const string &lit) {
    int L = (int)lit.size();
    int pos = 0;
    int i = 0;
    int n = (int)pat.size();
    while (i < n) {
        if (pat[i] == '*') { i++; continue; }
        int j = i;
        while (j < n && pat[j] != '*') j++;
        string seg = pat.substr(i, j - i);
        size_t f = lit.find(seg, pos);
        if (f == string::npos) return false;
        // leading segment must touch start
        if (pos == 0 && f != 0) return false;
        // trailing segment must touch end
        if (j == n && f + seg.size() != (size_t)L) return false;
        pos = (int)f + (int)seg.size();
        i = j;
    }
    return true;
}

bool solve() {
    int N; cin >> N;
    vector<string> s(N);
    vector<string> lit;
    for (int i = 0; i < N; i++) {
        cin >> s[i];
        if (s[i].find('*') == string::npos) lit.push_back(s[i]);
    }
    if (!lit.empty()) {
        for (size_t i = 1; i < lit.size(); i++)
            if (lit[i] != lit[0]) return false;
        for (int i = 0; i < N; i++) {
            if (s[i].find('*') == string::npos) continue;
            if (!wildcardMatch(s[i], lit[0])) return false;
        }
        return true;
    }
    // all patterns contain '*': check prefixes and suffixes
    vector<string> pre, suf;
    for (int i = 0; i < N; i++) {
        int f = (int)s[i].find('*');
        pre.push_back(s[i].substr(0, f));
        int l = (int)s[i].rfind('*');
        suf.push_back(s[i].substr(l + 1));
    }
    string P = *max_element(pre.begin(), pre.end(),
        [](const string &a, const string &b) { return a.size() < b.size(); });
    for (const string &p : pre)
        if (P.compare(0, p.size(), p) != 0) return false;
    string S = *max_element(suf.begin(), suf.end(),
        [](const string &a, const string &b) { return a.size() < b.size(); });
    for (const string &q : suf) {
        if (q.size() > S.size()) return false;
        if (S.compare(S.size() - q.size(), q.size(), q) != 0) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; cin >> T;
    while (T--) cout << (solve() ? "Y" : "N") << '\n';
    return 0;
}
// Time: O(total input length), Memory: O(total input length)
