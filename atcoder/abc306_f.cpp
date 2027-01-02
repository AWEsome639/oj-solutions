#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int bit[10005];int N;
void add(int i){for(;i<=N;i+=i&-i)bit[i]++;}
int sum(int i){int s=0;for(;i>0;i-=i&-i)s+=bit[i];return s;}
int main(){int M;scanf("%d %d",&N,&M);
 vector<pair<ll,int>> v;v.reserve((size_t)N*M);
 for(int i=1;i<=N;i++)for(int j=0;j<M;j++){ll x;scanf("%lld",&x);v.push_back({x,i});}
 sort(v.begin(),v.end());
 long long ans=0;
 for(int i=0;i<N;i++)bit[i]=0;
 for(auto&p:v){int lab=p.second;ans+=sum(N)-sum(lab);add(lab);}
 ll term1=(ll)M*(M+1)/2*((ll)N*(N-1)/2);
 printf("%lld\n",ans+term1);return 0;}
