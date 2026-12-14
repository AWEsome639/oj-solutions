#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;

int n, q;
vector<ll> A, B;

int countLE(ld r) {
    int p = 0, cnt = 0;
    for (int i = 0; i < n; i++) {
        while (p < n && (ld)B[p] * r < (ld)A[i]) p++;
        cnt += n - p;
    }
    return cnt;
}

ll gcd(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> q;
    A.resize(n); B.resize(n);
    for (int i = 0; i < n; i++) cin >> A[i];
    for (int i = 0; i < n; i++) cin >> B[i];
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    while (q--) {
        ll c;
        cin >> c;
        ld lo = (ld)A[0] / (ld)B[n - 1];
        ld hi = (ld)A[n - 1] / (ld)B[0];
        for (int it = 0; it < 80; it++) {
            ld mid = (lo + hi) / 2;
            if (countLE(mid) >= c) hi = mid;
            else lo = mid;
        }
        ld r = hi;
        ll bestA = A[0], bestB = B[n - 1];
        for (int i = 0; i < n; i++) {
            int p = lower_bound(B.begin(), B.end(), (ld)A[i] / r) - B.begin();
            if (p < n) {
                // candidate A[i]/B[p]
                if (bestA * B[p] < A[i] * bestB) {
                    bestA = A[i];
                    bestB = B[p];
                }
            }
        }
        ll g = gcd(bestA, bestB);
        cout << bestA / g << " " << bestB / g << "\n";
    }
    return 0;
}
// Time: O(q * (n log n + n log eps)), Memory: O(n)
