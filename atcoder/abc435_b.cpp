#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<ll>A(N);for(int i=0;i<N;i++)scanf("%lld",&A[i]);int ans=0;
 for(int l=0;l<N;l++){ll s=0;for(int r=l;r<N;r++){s+=A[r];bool ok=true;for(int i=l;i<=r;i++){if(s%A[i]==0){ok=false;break;}}if(ok)ans++;}}
 printf("%d\n",ans);return 0;}
