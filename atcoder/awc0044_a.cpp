#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;long long M;cin>>N>>M;
for(int i=0;i<N;i++){long long C,S;cin>>C>>S;long long cap=C-S;long long add=min(cap,M);S+=add;M-=add;cout<<S<<"\n";}
return 0;}
