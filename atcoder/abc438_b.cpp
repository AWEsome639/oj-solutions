#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;string S,T;cin>>N>>M>>S>>T;int best=1e9;for(int i=0;i+M<=N;i++){int c=0;for(int j=0;j<M;j++){int s=S[i+j]-'0',t=T[j]-'0';c+=(s-t+10)%10;}if(c<best)best=c;}cout<<best<<"\n";return 0;}
