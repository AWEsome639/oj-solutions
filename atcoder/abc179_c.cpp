#include <bits/stdc++.h>
using namespace std;

// ABC179 C: A * B + C = N, A,B,C positive integers, N <= 10^6.
// For every ordered pair (A,B) with A*B <= N-1, C = N - A*B is uniquely
// determined and positive.  Fixed A admits floor((N-1)/A) choices of B.
// Hence answer = sum_{A=1}^{N-1} floor((N-1)/A), computed in O(N).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    cin >> N;
    long long M = N - 1;
    long long ans = 0;
    for (long long A = 1; A <= M; ++A) ans += M / A;
    cout << ans << '\n';
    return 0;
}
