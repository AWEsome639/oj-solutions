#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    for (int i = 0; i + 1 < (int)S.size(); i += 2) swap(S[i], S[i + 1]);
    cout << S << "\n";
    return 0;
}
