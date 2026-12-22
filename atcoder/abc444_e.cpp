#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int M; vector<int> bit;
void add(int i,int v){for(;i<=M;i+=i&-i)bit[i]+=v;}
int sum(int i){int s=0;for(;i>0;i-=i&-i)s+=bit[i];return s;}
int main(){int N;ll D;if(scanf("%d %lld",&N,&D)!=2)return 0;vector<ll>A(N),B;for(int i=0;i<N;i++)scanf("%lld",&A[i]);B=A;sort(B.begin(),B.end());B.erase(unique(B.begin(),B.end()),B.end());M=B.size();bit.assign(M+1,0);
 ll ans=0;int l=0;
 for(int r=0;r<N;r++){
   int p=lower_bound(B.begin(),B.end(),A[r])-B.begin()+1;add(p,1);
   while(true){
     int hi=upper_bound(B.begin(),B.end(),A[r]+D-1)-B.begin();
     int lo=lower_bound(B.begin(),B.end(),A[r]-D+1)-B.begin();
     if(sum(hi)-sum(lo)>=2){int q=lower_bound(B.begin(),B.end(),A[l])-B.begin()+1;add(q,-1);l++;}
     else break;
   }
   ans+=(ll)(r-l+1);
 }
 printf("%lld\n",ans);return 0;}
