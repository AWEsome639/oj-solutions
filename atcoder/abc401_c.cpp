#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000000LL;
int main(){int n,k;cin>>n>>k;if(n<k){cout<<1<<"\n";return 0;}vector<long long>a(n+1);long long s=0;for(int i=0;i<k;i++){a[i]=1;s=(s+1)%MOD;}for(int i=k;i<=n;i++){a[i]=s;s=(s+a[i]-a[i-k]+MOD)%MOD;}cout<<a[n]%MOD<<"\n";return 0;}
