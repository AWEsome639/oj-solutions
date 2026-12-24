#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    int a = N / 100, b = (N / 10) % 10, c = N % 10;
    cout << (b * 100 + c * 10 + a) << " " << (c * 100 + a * 10 + b) << "\n";
    return 0;
}
