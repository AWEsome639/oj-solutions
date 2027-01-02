#include <bits/stdc++.h>
using namespace std;
__int128 g(__int128 x,__int128 y){while(y){__int128 t=x%y;x=y;y=t;}return x;}
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;long long Mll;cin>>N>>Mll;__int128 M=Mll,l=1;bool ok=true;
for(int i=0;i<N;i++){long long p;cin>>p;if(!ok)continue;__int128 gv=g(l,p);l=l/gv*(__int128)p;if(l>M)ok=false;}
cout<<(ok?"Yes":"No")<<"\n";return 0;}
