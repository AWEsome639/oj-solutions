#include <bits/stdc++.h>
using namespace std;

// Comparator for sorting strings according to the new order
struct CustomOrder {
    // Mapping from character to its order in X
    int order[26];
    CustomOrder(const string& X) {
        for (int i = 0; i < 26; ++i) {
            order[X[i] - 'a'] = i;
        }
    }
    // Comparison operator
    bool operator()(const string& a, const string& b) const {
        int n = min(a.size(), b.size());
        for (int i = 0; i < n; ++i) {
            int oa = order[a[i] - 'a'];
            int ob = order[b[i] - 'a'];
            if (oa != ob) return oa < ob;
        }
        return a.size() < b.size();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string X;
    int N;
    cin >> X >> N;
    vector<string> S(N);
    for (int i = 0; i < N; ++i) {
        cin >> S[i];
    }

    CustomOrder cmp(X);
    sort(S.begin(), S.end(), cmp);

    for (const string& name : S) {
        cout << name << '\n';
    }
    return 0;
}
