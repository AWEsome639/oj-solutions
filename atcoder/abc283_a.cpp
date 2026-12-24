#include <bits/stdc++.h>
using namespace std;
int main() {
    long long A, B;
    if (!(cin >> A >> B)) return 0;
    long long r = 1;
    for (int i = 0; i < B; ++i) r *= A;
    cout << r << "\n";
    return 0;
}
