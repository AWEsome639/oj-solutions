#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    string s;
    for (int i = 0; i < N; ++i) s += "10";
    s += "1";
    cout << s << "\n";
    return 0;
}
