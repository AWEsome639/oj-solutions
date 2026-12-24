#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<char> hasSon(N + 1, 0);
    for (int i = 0; i < M; ++i) {
        int A; char B;
        cin >> A >> B;
        if (B == 'M' && !hasSon[A]) { cout << "Yes\n"; hasSon[A] = 1; }
        else cout << "No\n";
    }
    return 0;
}
