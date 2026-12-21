#include <bits/stdc++.h>
using namespace std;
int main(){int T;scanf("%d",&T);while(T--){int N;scanf("%d",&N);vector<long long>S(N);for(int i=0;i<N;i++)scanf("%lld",&S[i]);
 multiset<long long> ms; for(int i=1;i<N-1;i++) ms.insert(S[i]);
 long long cur=S[0]; int cnt=1; bool ok=true;
 while(S[N-1] > 2*cur){ auto it=ms.upper_bound(2*cur); if(it==ms.begin()){ok=false;break;} --it; long long nxt=*it; if(nxt<=cur){ok=false;break;} ms.erase(it); cur=nxt; cnt++; }
 printf("%d\n", ok? cnt+1 : -1);
 } return 0;}
