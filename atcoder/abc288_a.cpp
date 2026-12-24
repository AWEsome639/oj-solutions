#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    for (int i = 0; i < N; ++i) {
        long long A, B; cin >> A >> B;
        cout << A + B << "\n";
    }
    return 0;
}
