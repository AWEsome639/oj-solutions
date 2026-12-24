#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    vector<int> A(M);
    long long sum = 0;
    for (int i = 0; i < M; ++i) {
        cin >> A[i];
        sum += A[i];
    }
    if (sum > N) {
        cout << -1 << '\n';
    } else {
        cout << N - sum << '\n';
    }
    return 0;
}
