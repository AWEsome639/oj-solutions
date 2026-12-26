#include <bits/stdc++.h>
using namespace std;

// ABC370 C: exactly the differing positions must be changed once each
// (M = Hamming distance). To make the array X lexicographically smallest:
// 1) Any change that decreases a character gives a string < current S, while
//    an increasing change gives > current S, so all decreasing changes come
//    first. Among decreasing positions, changing the leftmost one yields the
//    lexicographically smallest next string. Thus process positions with
//    S[i] > T[i] in increasing index order.
// 2) Once only increasing positions remain, the string with the latest change
//    is smallest (at the earliest differing index it keeps the smaller old
//    char), so process positions with S[i] < T[i] in decreasing index order.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S, T;
    if (!(cin >> S >> T)) return 0;
    int n = (int)S.size();
    vector<string> X;
    for (int i = 0; i < n; ++i) {
        if (S[i] > T[i]) {
            S[i] = T[i];
            X.push_back(S);
        }
    }
    for (int i = n - 1; i >= 0; --i) {
        if (S[i] < T[i]) {
            S[i] = T[i];
            X.push_back(S);
        }
    }
    cout << X.size() << '\n';
    for (size_t i = 0; i < X.size(); ++i) cout << X[i] << '\n';
    return 0;
}
