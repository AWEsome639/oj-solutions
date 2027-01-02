#include <bits/stdc++.h>
int main(){int N;if(scanf("%d",&N)!=1)return 0;std::vector<int> pre(N+1,0);
for(int i=1;i<=N;i++){int a;scanf("%d",&a);pre[i]=pre[i-1]+(a==1);}
int Q;if(scanf("%d",&Q)!=1)return 0;
while(Q--){int l,r;scanf("%d %d",&l,&r);int w=pre[r]-pre[l-1],t=r-l+1;
 if(w*2>t)printf("win\n");else if(w*2<t)printf("lose\n");else printf("draw\n");}
return 0;}
