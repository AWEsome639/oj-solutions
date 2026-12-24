#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int X;
    if (!(cin >> X)) return 0;
    int sum = 0;
    for (int i = 1; i <= 9; ++i)
        for (int j = 1; j <= 9; ++j)
            if (i * j != X) sum += i * j;
    cout << sum << "\n";
    return 0;
}
