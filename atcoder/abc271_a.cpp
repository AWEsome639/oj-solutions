#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    const char *hex = "0123456789ABCDEF";
    cout << hex[(N >> 4) & 0xF] << hex[N & 0xF] << "\n";
    return 0;
}
