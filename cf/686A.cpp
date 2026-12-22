#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long x;
    cin >> n >> x;
    int upset = 0;
    for (int i = 0; i < n; ++i) {
        char c;
        long long d;
        cin >> c >> d;
        if (c == '+') {
            x += d;
        } else {
            if (x >= d) {
                x -= d;
            } else {
                ++upset;
            }
        }
    }
    cout << x << " " << upset << endl;
    return 0;
}