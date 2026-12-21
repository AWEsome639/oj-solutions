#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int T;scanf("%d",&T);while(T--){int N;scanf("%d",&N);vector<ll>a(N);for(int i=0;i<N;i++)scanf("%lld",&a[i]);
 map<ll,int> mp;for(int i=0;i<N;i++)mp[a[i]]++;
 if(mp.size()==1){printf("Yes\n");continue;}
 if(mp.size()==2){auto it=mp.begin();ll v1=it->first;int c1=it->second;++it;ll v2=it->first;int c2=it->second;if(v1==-v2&&abs(c1-c2)<=1){printf("Yes\n");continue;}}
 sort(a.begin(),a.end(),[](ll x,ll y){return llabs(x)<llabs(y);});
 bool ok=true;ll a0=llabs(a[0]),a1=llabs(a[1]);
 if(a1==a0)ok=false;
 for(int i=0;i+1<N&&ok;i++){ if((__int128)llabs(a[i])*a1 != (__int128)llabs(a[i+1])*a0) ok=false; }
 if(ok){bool allsame=true,alt=true;for(int i=1;i<N;i++){if((a[i]>0)!=(a[0]>0))allsame=false;if((a[i]>0)==(a[i-1]>0))alt=false;}if(!allsame&&!alt)ok=false;}
 printf("%s\n",ok?"Yes":"No");
 }return 0;}
