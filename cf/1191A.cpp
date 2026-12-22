#include <bits/stdc++.h>
using namespace std;
int main() {
    int x;
    cin >> x;
    int ans = 0;
    char c = 'D';
    for(int i = 0; i <=2; ++i) {
        int mod = (x + i) % 4;
        if(mod == 1) { ans = i; c = 'A'; break; }
        if(mod == 3 && c > 'B') { ans = i; c = 'B'; }
        if(mod == 2 && c > 'C') { ans = i; c = 'C'; }
        if(mod == 0 && c > 'D') { ans = i; c = 'D'; }
    }
    cout << ans << " " << c << endl;
}