#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K, M;
    cin >> N >> K >> M;

    int sum = 0;
    for (int i = 0; i < N - 1; ++i) {
        int a;
        cin >> a;
        sum += a;
    }

    int need = N * M - sum;
    if (need <= 0) {
        cout << 0 << "\n";
    } else if (need <= K) {
        cout << need << "\n";
    } else {
        cout << -1 << "\n";
    }

    return 0;
}
