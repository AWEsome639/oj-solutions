#include <bits/stdc++.h>
using namespace std;
int main(){char buf[200005];if(scanf("%s",buf)!=1)return 0;int Q;if(scanf("%d",&Q)!=1)return 0;while(Q--){int L,R;scanf("%d %d",&L,&R);long long cs=0,csm=0,cnt=0;for(int i=L-1;i<R;i++){char c=buf[i];if(c=='s'){cnt+=csm;cs++;}else if(c=='m'){csm+=cs;}}printf("%lld\n",cnt);}return 0;}
