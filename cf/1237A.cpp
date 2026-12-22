#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> a(n), res(n);
    for(int i=0;i<n;++i) cin >> a[i];
    int odd_cnt = 0;
    for(int i=0;i<n;++i){
        if(a[i]%2==0){
            res[i]=a[i]/2;
        }else{
            if(odd_cnt%2==0) res[i]=(a[i]+1)/2;
            else res[i]=(a[i]-1)/2;
            ++odd_cnt;
        }
    }
    for(int i=0;i<n;++i) cout << res[i] << '\n';
    return 0;
}