#include <bits/stdc++.h>
using namespace std;

// ABC153 B: Common Raccoon vs Monster
// Each special move can be used at most once; all A_i are positive, so using
// every move maximizes total damage.  Answer Yes iff sum(A_i) >= H.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long H;
    int N;
    cin >> H >> N;
    long long sum = 0;
    for (int i = 0; i < N; ++i) {
        long long a;
        cin >> a;
        sum += a;
    }
    cout << (sum >= H ? "Yes\n" : "No\n");
    return 0;
}
