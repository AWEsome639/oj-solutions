#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,Q;scanf("%d %d",&N,&Q);vector<ll>A(N);for(int i=0;i<N;i++)scanf("%lld",&A[i]);sort(A.begin(),A.end());
 vector<ll> pref(N+1,0);for(int i=0;i<N;i++)pref[i+1]=pref[i]+A[i];ll T=pref[N];
 while(Q--){ll b;scanf("%lld",&b);ll lim=b-1;int k=(int)(upper_bound(A.begin(),A.end(),lim)-A.begin());ll S=pref[k]+lim*(ll)(N-k);if(S>=T)printf("-1\n");else printf("%lld\n",S+1);}
 return 0;}
