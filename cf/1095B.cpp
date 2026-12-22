#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for(int &x : a) cin >> x;
    sort(a.begin(), a.end());
    int ans = min(a[n-2] - a[0], a[n-1] - a[1]);
    cout << ans << endl;
    return 0;
}