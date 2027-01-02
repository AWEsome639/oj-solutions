#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main(){int N,K;ull P;scanf("%d %d %llu",&N,&K,&P);
 vector<ull> A(N);for(int i=0;i<N;i++)scanf("%llu",&A[i]);
 int n1=N/2,n2=N-n1;
 vector<vector<ull>> g1(K+1),g2(K+1);
 for(int mask=0;mask<(1<<n1);mask++){int c=0;ull s=0;bool ok=true;
  for(int i=0;i<n1;i++)if(mask>>i&1){c++;s+=A[i];if(s>P){ok=false;break;}}
  if(ok&&c<=K)g1[c].push_back(s);}
 for(int mask=0;mask<(1<<n2);mask++){int c=0;ull s=0;bool ok=true;
  for(int i=0;i<n2;i++)if(mask>>i&1){c++;s+=A[n1+i];if(s>P){ok=false;break;}}
  if(ok&&c<=K)g2[c].push_back(s);}
 for(int c=0;c<=K;c++){sort(g2[c].begin(),g2[c].end());}
 long long ans=0;
 for(int c1=0;c1<=K;c1++){
   int c2=K-c1;if(c2<0||c2>K)continue;
   if(g2[c2].empty())continue;
   for(ull s1:g1[c1]){
     ull lim=P-s1;
     ans += upper_bound(g2[c2].begin(),g2[c2].end(),lim)-g2[c2].begin();
   }
 }
 printf("%lld\n",ans);return 0;}
