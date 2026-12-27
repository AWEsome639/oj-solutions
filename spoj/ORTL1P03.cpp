#include <bits/stdc++.h>
using namespace std;

int main() {
    int M, N, P;
    cin >> M >> N >> P;

    int R;
    if (M < N) {
        R = M * N + P;
    } else {
        R = (M + N) * P;
    }

    cout << R << '\n';
    return 0;
}
