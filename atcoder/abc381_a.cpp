#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    string S;
    cin >> S;
    bool ok = (N % 2 == 1);
    int mid = (N - 1) / 2;
    if (ok) {
        for (int i = 0; i < mid; ++i) if (S[i] != '1') ok = false;
        if (S[mid] != '/') ok = false;
        for (int i = mid + 1; i < N; ++i) if (S[i] != '2') ok = false;
    }
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
