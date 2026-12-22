#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, x, c1 = 0, c2 = 0;
    cin >> n;
    for(int i = 0; i < n; ++i) {
        cin >> x;
        if(x == 1) ++c1;
        else ++c2;
    }
    int teams = min(c1, c2);
    c1 -= teams;
    teams += c1 / 3;
    cout << teams << endl;
    return 0;
}