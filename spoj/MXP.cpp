#include <bits/stdc++.h>
using namespace std;

// Max Power: find index k maximizing a_k ^ b_k
int main() {
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (int &x : a) cin >> x;
    for (int &x : b) cin >> x;

    int idx = 0; // 0-based index of max
    long double max_key = b[0] * logl((long double)a[0]);
    for (int i = 1; i < n; ++i) {
        long double key = b[i] * logl((long double)a[i]);
        if (key > max_key) {
            max_key = key;
            idx = i;
        }
    }
    cout << (idx + 1) << endl; // 1-based index
    return 0;
}
