#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for(int &x : a) cin >> x;
    int l = 0, r = n-1;
    int s = 0, d = 0;
    bool turn = true;
    while(l <= r) {
        if(a[l] >= a[r]) {
            if(turn) s += a[l];
            else d += a[l];
            l++;
        } else {
            if(turn) s += a[r];
            else d += a[r];
            r--;
        }
        turn = !turn;
    }
    cout << s << " " << d << endl;
    return 0;
}