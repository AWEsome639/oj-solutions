#include <bits/stdc++.h>
using namespace std;

// Function to count the number of trailing zeros in binary representation
// i.e., the number of times n is divisible by 2
int count_trailing_zeros(int n) {
    int cnt = 0;
    while (n % 2 == 0) {
        n /= 2;
        ++cnt;
    }
    return cnt;
}

int main() {
    int N;
    cin >> N;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    int ans = INT_MAX;
    for (int i = 0; i < N; ++i) {
        ans = min(ans, count_trailing_zeros(A[i]));
    }
    cout << ans << endl;
    return 0;
}
