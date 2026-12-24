#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    string s;
    for (int i = 1; i <= N; ++i) s += (i % 3 == 0 ? 'x' : 'o');
    cout << s << "\n";
    return 0;
}
