#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    long long N;
    if (!(cin >> S >> N)) return 0;
    int L = (int)S.size();
    long long val = 0;
    for (int i = 0; i < L; ++i) {
        val <<= 1;
        if (S[i] == '1') val |= 1;
    }
    if (val > N) {
        cout << -1 << '\n';
        return 0;
    }
    for (int i = 0; i < L; ++i) {
        if (S[i] != '?') continue;
        long long bit = 1LL << (L - 1 - i);
        if (val + bit <= N) val += bit;
    }
    cout << val << '\n';
    return 0;
}
