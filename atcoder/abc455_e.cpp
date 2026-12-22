#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;string S;if(scanf("%d",&N)!=1)return 0;cin>>S;
 int off=N+2;vector<int> ca(2*N+5,0),cb(2*N+5,0),cc(2*N+5,0);
 unordered_map<ll,ll> tm;tm.reserve((size_t)N*2+10);
 int a=0,b=0,c=0; // a=#A-#B, b=#A-#C, c=#B-#C
 auto upd=[&](vector<int>&arr,int v){arr[v+off]++;};
 ca[a+off]++;cb[b+off]++;cc[c+off]++;tm[(ll)(a+off)*1000003LL+(ll)(b+off)]=1;
 ll eAB=0,eAC=0,eBC=0,t=0;
 for(int i=0;i<N;i++){char ch=S[i];if(ch=='A'){a++;b++;}else if(ch=='B'){a--;c++;}else{b--;c--;}
   eAB+=ca[a+off];eAC+=cb[b+off];eBC+=cc[c+off];
   ll key=(ll)(a+off)*1000003LL+(ll)(b+off);t+=tm[key];
   ca[a+off]++;cb[b+off]++;cc[c+off]++;tm[key]++;
 }
 ll tot=(ll)N*(N+1)/2;ll ans=tot-eAB-eAC-eBC+2*t;printf("%lld\n",ans);return 0;}
