#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    char c1, c2;
    if (!(cin >> N >> c1 >> c2)) return 0;
    string S;
    cin >> S;
    for (char& ch : S) if (ch != c1) ch = c2;
    cout << S << "\n";
    return 0;
}
