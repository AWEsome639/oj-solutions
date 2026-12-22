#include <bits/stdc++.h>
using namespace std;
int main() {
    int x, cnt=0;
    cin >> x;
    while(x) {
        cnt += x&1;
        x >>=1;
    }
    cout << cnt << endl;
    return 0;
}