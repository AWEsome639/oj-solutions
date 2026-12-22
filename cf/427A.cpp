#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, a, officers = 0, ans = 0;
    cin >> n;
    for(int i = 0; i < n; ++i) {
        cin >> a;
        if(a == -1) {
            if(officers > 0) officers--;
            else ans++;
        } else {
            officers += a;
        }
    }
    cout << ans << endl;
    return 0;
}