#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll f(ll x){ll s=0;while(x>0){s+=x%10;x/=10;}return s;}
int main(){int N;cin>>N;ll T=1,cur=1;for(int i=1;i<=N;i++){cur=T;T+=f(cur);}cout<<cur<<"\n";return 0;}
