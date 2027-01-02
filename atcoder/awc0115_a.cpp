#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;cin>>N;vector<ll>A(N);ll mx=0;for(auto&x:A){cin>>x;mx=max(mx,x);}
 ll s=0;for(auto&x:A)s+=mx-x;cout<<s<<endl;return 0;}
