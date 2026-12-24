#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    cin >> N;
    string S, T;
    cin >> S >> T;
    string ans;
    for (int i = 0; i < N; ++i) {
        ans += S[i];
        ans += T[i];
    }
    cout << ans << "\n";
    return 0;
}
