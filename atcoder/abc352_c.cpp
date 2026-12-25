#include <bits/stdc++.h>
using namespace std;

// ABC352 C: For order P1(bottom),...,PN(top), when giant Pk is placed,
// its shoulders are at sum_{j<=k} A_{Pj}, so its head is at
// sum_{j<k} A_{Pj} + B_{Pk}. Thus the top head height is
// sum_i A_i + (B_{top} - A_{top}). Choose the giant with maximum B_i-A_i
// as the top giant; the order of the others does not affect the result.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    long long sumA = 0, maxDiff = LLONG_MIN;
    for (int i = 0; i < N; ++i) {
        long long A, B;
        cin >> A >> B;
        sumA += A;
        maxDiff = max(maxDiff, B - A);
    }
    cout << sumA + maxDiff << '\n';
    return 0;
}
