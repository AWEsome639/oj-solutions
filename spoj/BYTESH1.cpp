#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    vector<int> ns(T); int mx=2;
    for(int i=0;i<T;i++){scanf("%d",&ns[i]); if(ns[i]>mx) mx=ns[i];}
    vector<int> a(mx+1);
    a[0]=1; if(mx>=1)a[1]=1; if(mx>=2)a[2]=2;
    for(int i=3;i<=mx;i++) a[i]=(2*a[i-1]+a[i-3])%10000;
    for(int i=0;i<T;i++) printf("%d\n", a[ns[i]]%10000);
    return 0;
}
