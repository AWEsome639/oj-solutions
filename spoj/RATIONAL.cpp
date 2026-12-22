#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;vector<int> qs(T);int mx=0;for(int i=0;i<T;i++){scanf("%d",&qs[i]);if(qs[i]>mx)mx=qs[i];}
 vector<int> phi(mx+1);for(int i=0;i<=mx;i++)phi[i]=i;for(int i=2;i<=mx;i++){if(phi[i]==i){for(int j=i;j<=mx;j+=i)phi[j]-=phi[j]/i;}}
 vector<long long> pref(mx+1,0);for(int i=1;i<=mx;i++)pref[i]=pref[i-1]+phi[i];
 string out;out.reserve((size_t)T*16);char buf[24];for(int n:qs){int l=sprintf(buf,"%lld\n",pref[n]-1);out.append(buf,l);}fwrite(out.data(),1,out.size(),stdout);return 0;}
