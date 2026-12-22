#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for(int i=0;i<n;++i) {
        cin >> a[i];
        if(a[i]%2==0) a[i]--;
    }
    for(int i=0;i<n;++i) {
        cout << a[i] << " \n"[i==n-1];
    }
    return 0;
}