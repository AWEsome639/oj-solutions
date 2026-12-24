#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    vector<int> A(N);
    int total = 0;
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
        total += A[i];
    }

    sort(A.rbegin(), A.rend());

    int count = 0;
    for (int i = 0; i < N; ++i) {
        // condition: A[i] * 4 * M >= total
        if (A[i] * 4 * M >= total) {
            count++;
        }
    }

    if (count >= M) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }

    return 0;
}
