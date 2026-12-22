#include <bits/stdc++.h>
using namespace std;
int main() {
    int a, b, s;
    cin >> a >> b >> s;
    int need = abs(a) + abs(b);
    if (need <= s && (s - need) % 2 == 0) cout << "Yes\n";
    else cout << "No\n";
    return 0;
}