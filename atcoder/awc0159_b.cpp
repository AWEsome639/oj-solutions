#include <bits/stdc++.h>
using namespace std;
int main(){int N; long long K; if(scanf("%d %lld",&N,&K)!=2)return 0;
 vector<long long> A(N); for(int i=0;i<N;i++) scanf("%lld",&A[i]);
 sort(A.begin(),A.end());
 long long ans=0; int j=0;
 for(int i=0;i<N;i++){ while(j<N && A[j] < A[i]+K) j++;
  if(j<N && A[j]==A[i]+K){ long long c1=1; while(i+1<N&&A[i+1]==A[i]){i++;c1++;}
   long long c2=1; int k=j; while(k+1<N&&A[k+1]==A[j]){k++;c2++;}
   ans+=c1*c2; j=k+1; }
 }
 printf("%lld\n",ans); return 0;}
