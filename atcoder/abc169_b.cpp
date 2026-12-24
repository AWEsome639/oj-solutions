#include <bits/stdc++.h>
using namespace std;

// Maximum allowed product
const long long LIMIT = 1000000000000000000LL;

int main() {
    int N;
    cin >> N;
    vector<long long> A(N);
    bool has_zero = false;
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
        if (A[i] == 0) has_zero = true;
    }
    if (has_zero) {
        cout << 0 << endl;
        return 0;
    }
    long long prod = 1;
    for (int i = 0; i < N; ++i) {
        // Check if prod * A[i] would exceed LIMIT
        if (A[i] > LIMIT / prod) {
            cout << -1 << endl;
            return 0;
        }
        prod *= A[i];
    }
    cout << prod << endl;
    return 0;
}
