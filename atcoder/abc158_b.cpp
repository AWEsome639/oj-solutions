#include <bits/stdc++.h>
using namespace std;

int main() {
    long long N, A, B;
    cin >> N >> A >> B;
    long long cycle = A + B;
    long long full = N / cycle;
    long long rem = N % cycle;
    long long ans = full * A + min(rem, A);
    cout << ans << "\n";
    return 0;
}
