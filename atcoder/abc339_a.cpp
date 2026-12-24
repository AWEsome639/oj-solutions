#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    size_t pos = S.rfind('.');
    cout << S.substr(pos + 1) << "\n";
    return 0;
}
