#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
long long N,K;cin>>N>>K;
long long sh=K%N;
for(long long i=1;i<=N;i++){long long v=((i-sh-1)%N+N)%N+1;cout<<v<<"\n";}
return 0;}
