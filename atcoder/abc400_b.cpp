#include <bits/stdc++.h>
using namespace std;
int main(){long long n,m;cin>>n>>m;__int128 s=0,t=1;for(long long i=0;i<=m;i++){s+=t;if(s>1000000000LL)break;t*=n;}if(s>1000000000LL)cout<<"inf\n";else cout<<(long long)s<<"\n";return 0;}
