#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, D;
    if (!(cin >> N >> D)) return 0;
    string S;
    cin >> S;
    int cookies = 0;
    for (char c : S) if (c == '@') ++cookies;
    cout << (N - cookies + D) << "\n";
    return 0;
}
