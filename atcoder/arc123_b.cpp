#include <cstdio>
#include <algorithm>
#include <vector>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
 std::vector<long long>A(n),B(n),C(n);
 for(int i=0;i<n;i++)scanf("%lld",&A[i]);for(int i=0;i<n;i++)scanf("%lld",&B[i]);for(int i=0;i<n;i++)scanf("%lld",&C[i]);
 std::sort(A.begin(),A.end());std::sort(B.begin(),B.end());std::sort(C.begin(),C.end());
 int j=0,k=0,ans=0;
 for(int i=0;i<n;i++){
  while(j<n&&B[j]<=A[i])j++;
  if(j==n)break;
  while(k<n&&C[k]<=B[j])k++;
  if(k==n)break;
  ans++;j++;k++;
 }
 printf("%d\n",ans);return 0;}
