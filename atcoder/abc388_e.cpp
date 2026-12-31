#include <bits/stdc++.h>
using namespace std;
int main(){int N;scanf("%d",&N);vector<long long>A(N);for(int i=0;i<N;i++)scanf("%lld",&A[i]);
int lo=0,hi=N/2;
while(lo<hi){int mid=(lo+hi+1)/2;bool ok=true;
 for(int i=0;i<mid;i++){if(A[i]*2>A[N-mid+i]){ok=false;break;}}
 if(ok)lo=mid;else hi=mid-1;}
printf("%d\n",lo);return 0;}
