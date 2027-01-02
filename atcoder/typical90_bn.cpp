#include <bits/stdc++.h>
using namespace std;
int main(){int N;scanf("%d",&N);vector<int> L(N),R(N);
 for(int i=0;i<N;i++)scanf("%d %d",&L[i],&R[i]);
 long double ans=0;
 for(int i=0;i<N;i++)for(int j=i+1;j<N;j++){
   long long cnt=0;
   for(int x=L[i];x<=R[i];x++){
     int hi=min(R[j],x-1);
     if(hi>=L[j])cnt+=hi-L[j]+1;
   }
   long double li=R[i]-L[i]+1, lj=R[j]-L[j]+1;
   ans += (long double)cnt/(li*lj);
 }
 printf("%.12Lf\n",ans);return 0;}
