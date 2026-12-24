#include <bits/stdc++.h>
// S_n = S_{n-1}, n, S_{n-1}
// Build recursively, print with spaces

using namespace std;

// Recursively build S_n into vector<int> &res
void build(int n, vector<int> &res) {
    if (n == 1) {
        res.push_back(1);
        return;
    }
    build(n - 1, res);
    res.push_back(n);
    build(n - 1, res);
}

int main() {
    int N;
    cin >> N;
    vector<int> ans;
    build(N, ans);
    for (size_t i = 0; i < ans.size(); ++i) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
