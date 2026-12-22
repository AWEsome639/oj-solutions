#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, cnt = 0;
    cin >> n;
    for (int l = 1; l < n; ++l) {
        if (n % l == 0) ++cnt;
    }
    cout << cnt << endl;
    return 0;
}