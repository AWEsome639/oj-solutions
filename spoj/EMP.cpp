#include <bits/stdc++.h>
using namespace std;

// EMP - University Employees
// Input: N M (N,M <= 1e9)
// Output: W (number of employees) or 0 if indeterminate

int main() {
    long long N, M;
    cin >> N >> M;
    // If N==0 or M==0, multiple/indeterminate solutions
    if (N == 0 || M == 0) {
        cout << 0 << endl;
    } else {
        cout << N + M << endl;
    }
    return 0;
}
