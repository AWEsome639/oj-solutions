#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int A, B;
    if (!(cin >> A >> B)) return 0;
    int s = A + B;
    cout << (s + 1) % 10 << "\n";
    return 0;
}
