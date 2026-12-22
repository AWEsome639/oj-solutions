#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<long long> A(n);
    long long S = 0, minOdd = 1e18;
    for (int i = 0; i < n; ++i) {
        cin >> A[i];
        S += A[i];
        if (A[i] % 2 == 1) minOdd = min(minOdd, A[i]);
    }
    if (S % 2 == 0) {
        cout << S / 2 << endl;
    } else {
        cout << (S - (minOdd == 1e18 ? 0 : minOdd)) / 2 << endl;
    }
    return 0;
}