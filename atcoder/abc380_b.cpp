#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    vector<int> A;
    int cur = 0;
    for (size_t i = 1; i < S.size(); ++i) {
        if (S[i] == '-') ++cur;
        else { A.push_back(cur); cur = 0; }
    }
    for (size_t i = 0; i < A.size(); ++i) {
        if (i) cout << ' ';
        cout << A[i];
    }
    cout << "\n";
    return 0;
}
