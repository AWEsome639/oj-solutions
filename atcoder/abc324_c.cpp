#include <bits/stdc++.h>
using namespace std;

// Check if s and t are equal
bool is_equal(const string& s, const string& t) {
    return s == t;
}

// Check if t can be obtained by inserting one character into s
bool is_insert(const string& s, const string& t) {
    // t is longer by exactly 1
    int n = s.size(), m = t.size();
    if (m != n + 1) return false;
    int i = 0, j = 0;
    bool used = false;
    while (i < n && j < m) {
        if (s[i] == t[j]) {
            ++i; ++j;
        } else if (!used) {
            used = true;
            ++j;
        } else {
            return false;
        }
    }
    // If we never used the insertion, it must be at the end
    return true;
}

// Check if t can be obtained by deleting one character from s
bool is_delete(const string& s, const string& t) {
    // t is shorter by exactly 1
    int n = s.size(), m = t.size();
    if (m != n - 1) return false;
    int i = 0, j = 0;
    bool used = false;
    while (i < n && j < m) {
        if (s[i] == t[j]) {
            ++i; ++j;
        } else if (!used) {
            used = true;
            ++i;
        } else {
            return false;
        }
    }
    // If we never used the deletion, it must be at the end
    return true;
}

// Check if t can be obtained by changing one character in s
bool is_replace(const string& s, const string& t) {
    int n = s.size(), m = t.size();
    if (n != m) return false;
    int diff = 0;
    for (int i = 0; i < n; ++i) {
        if (s[i] != t[i]) ++diff;
        if (diff > 1) return false;
    }
    return diff == 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string T;
    cin >> N >> T;
    vector<int> ans;
    for (int i = 1; i <= N; ++i) {
        string S;
        cin >> S;
        if (is_equal(S, T) ||
            is_insert(S, T) ||
            is_delete(S, T) ||
            is_replace(S, T)) {
            ans.push_back(i);
        }
    }
    cout << ans.size() << '\n';
    for (int i = 0; i < (int)ans.size(); ++i) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
