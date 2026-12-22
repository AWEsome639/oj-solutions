#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k, sum = 0, cnt = 0;
    cin >> n >> k;
    int time_left = 240 - k;
    for (int i = 1; i <= n; ++i) {
        sum += 5 * i;
        if (sum > time_left) break;
        cnt++;
    }
    cout << cnt << endl;
    return 0;
}