#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){ll K,M;if(scanf("%lld %lld",&K,&M)!=2)return 0;string S;cin>>S;int N;scanf("%d",&N);vector<ll>A(N),B(N),C(N);for(int i=0;i<N;i++)scanf("%lld %lld %lld",&A[i],&B[i],&C[i]);
 vector<ll> pos(K);for(int j=0;j<K;j++)pos[j]=j;
 for(int i=N-1;i>=0;i--){ll a=A[i],b=B[i],c=C[i];ll len=b-a;
   for(int j=0;j<K;j++){ll p=pos[j];if(p<c){}else if(p<c+len){pos[j]=a+(p-c);}else{pos[j]=p-len;}}
 }
 string out;out.resize(K);for(int j=0;j<K;j++)out[j]=S[(size_t)pos[j]];cout<<out<<"\n";return 0;}
