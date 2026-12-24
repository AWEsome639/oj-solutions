#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    int lower = (N / 5) * 5;
    int upper = min(lower + 5, 100);
    if (N - lower <= upper - N) cout << lower << "\n";
    else cout << upper << "\n";
    return 0;
}
