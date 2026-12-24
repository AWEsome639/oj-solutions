#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    for (int x = 0; x <= N; ++x)
        for (int y = 0; y + x <= N; ++y)
            for (int z = 0; z + y + x <= N; ++z)
                cout << x << ' ' << y << ' ' << z << "\n";
    return 0;
}
