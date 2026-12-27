#include <bits/stdc++.h>
using namespace std;

// Function to get the canonical form of a snowflake
vector<int> canonical(const vector<int>& a) {
    vector<int> res(12), rev(12);
    // Copy original sequence twice
    for (int i = 0; i < 6; ++i) {
        res[i] = a[i];
        res[i + 6] = a[i];
    }
    // Copy reversed sequence twice
    for (int i = 0; i < 6; ++i) {
        rev[i] = a[5 - i];
        rev[i + 6] = a[5 - i];
    }
    vector<int> best(6);
    bool first = true;
    // Try all rotations for both original and reversed
    for (int start = 0; start < 6; ++start) {
        vector<int> cur(6), cur_rev(6);
        for (int i = 0; i < 6; ++i) {
            cur[i] = res[start + i];
            cur_rev[i] = rev[start + i];
        }
        if (first || cur < best) best = cur;
        if (cur_rev < best) best = cur_rev;
        first = false;
    }
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    unordered_set<string> seen;
    bool found = false;
    for (int i = 0; i < n; ++i) {
        vector<int> a(6);
        for (int j = 0; j < 6; ++j)
            cin >> a[j];
        vector<int> can = canonical(a);
        // Serialize to string for unordered_set
        string key;
        for (int x : can) {
            key += to_string(x) + ",";
        }
        if (seen.count(key)) {
            found = true;
            break;
        }
        seen.insert(key);
    }
    if (found)
        cout << "Twin snowflakes found." << endl;
    else
        cout << "No two snowflakes are alike." << endl;
    return 0;
}
