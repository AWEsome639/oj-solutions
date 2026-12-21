#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;vector<ll>pref(N+1,0);for(int i=1;i<=N;i++){ll a;scanf("%lld",&a);pref[i]=pref[i-1]+a;}ll off=0;string out;
 while(Q--){int t;scanf("%d",&t);if(t==1){ll c;scanf("%lld",&c);off=(off+c)%N;}else{int l,r;scanf("%d %d",&l,&r);int start=(int)((off+l-1)%N);int len=r-l+1;int end=start+len-1;ll s;
   if(end<N)s=pref[end+1]-pref[start];else s=(pref[N]-pref[start])+pref[end-N+1];out+=to_string(s);out+='\n';}}
 fputs(out.c_str(),stdout);return 0;}
