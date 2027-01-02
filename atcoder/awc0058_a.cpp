#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;long long P,T,C;cin>>N>>P>>T>>C;
long long mx=P;for(int i=0;i<N-1;i++){long long s;cin>>s;mx=max(mx,s);}
if(P>=T)cout<<0<<"\n";
else if(mx>=T)cout<<C<<"\n";
else cout<<-1<<"\n";
return 0;}
