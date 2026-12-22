#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;vector<ll>A(N);for(int i=0;i<N;i++)scanf("%lld",&A[i]);sort(A.begin(),A.end());string out;out.reserve((size_t)Q*12);
 while(Q--){ll X,Y;scanf("%lld %lld",&X,&Y);int l=lower_bound(A.begin(),A.end(),X)-A.begin();ll th=X+Y-(ll)l;
   int lo=l,hi=N-1,ans=-1;
   while(lo<=hi){int mid=(lo+hi)/2;if(A[mid]-(ll)mid<th){ans=mid;lo=mid+1;}else hi=mid-1;}
   ll j=(ans>=0)?(ll)(ans-l+1):0;
   ll res=X+Y-1+j;out+=to_string(res);out+='\n';}
 fputs(out.c_str(),stdout);return 0;}
