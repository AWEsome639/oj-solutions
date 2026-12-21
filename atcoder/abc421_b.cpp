#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll f(ll x){ll r=0;while(x>0){r=r*10+x%10;x/=10;}return r;}
int main(){ll X,Y;cin>>X>>Y;ll a=X,b=Y;for(int i=3;i<=10;i++){ll c=f(a+b);a=b;b=c;}cout<<b<<"\n";return 0;}
