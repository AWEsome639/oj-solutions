#include <bits/stdc++.h>
using namespace std;
int main() {
    long long res = 1, x;
    for (int i = 0; i < 6; ++i) {
        cin >> x;
        res *= x;
    }
    cout << res << endl;
    return 0;
}