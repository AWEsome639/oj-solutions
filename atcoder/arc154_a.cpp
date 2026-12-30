#include <cstdio>
#include <cstring>
#include <algorithm>
int main(){int n;char A[200005],B[200005];if(scanf("%d %s %s",&n,A,B)!=3)return 0;
 bool sw=false;
 for(int i=0;i<n;i++){
  if(i==0){ if(A[0]>B[0])sw=true; }
  else if(!sw){ if(A[i]>B[i])std::swap(A[i],B[i]); }
  else { if(A[i]<B[i])std::swap(A[i],B[i]); }
 }
 const long long M=998244353;long long a=0,b=0;
 for(int i=0;i<n;i++){a=(a*10+(A[i]-'0'))%M;b=(b*10+(B[i]-'0'))%M;}
 printf("%lld\n",a*b%M);return 0;}
