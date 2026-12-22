#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, a[101]={0}, x, ans=0;
    cin >> n;
    for(int i=0;i<n;++i){
        cin >> x;
        a[x]++;
        ans = max(ans, a[x]);
    }
    cout << ans << endl;
    return 0;
}