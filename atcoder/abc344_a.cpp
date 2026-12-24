#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    size_t first = S.find('|');
    size_t second = S.find('|', first + 1);
    cout << S.substr(0, first) + S.substr(second + 1) << "\n";
    return 0;
}
