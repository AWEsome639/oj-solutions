#include <bits/stdc++.h>
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;
std::vector<long long> A(N+1);for(int i=1;i<=N;i++)A[i]=i;
int rev=0;
while(Q--){int t;scanf("%d",&t);
 if(t==1){int x;long long y;scanf("%d %lld",&x,&y);int idx=rev?(N+1-x):x;A[idx]=y;}
 else if(t==2){rev^=1;}
 else {int x;scanf("%d",&x);int idx=rev?(N+1-x):x;printf("%lld\n",A[idx]);}
}
return 0;}
