#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;string S;if(!(cin>>N>>S))return 0;int off=N+2;int M=2*N+20;vector<int> bit(M+2,0);
 auto add=[&](int idx){for(int i=idx;i<=M;i+=i&-i)bit[i]++;};
 auto sum=[&](int idx){int s=0;for(int i=idx;i>0;i-=i&-i)s+=bit[i];return s;};
 int p=0;ll ans=0;add(p+off);
 for(int i=0;i<N;i++){if(S[i]=='A')p++;else if(S[i]=='B')p--;ans+=sum(p+off-1);add(p+off);}
 printf("%lld\n",ans);return 0;}
