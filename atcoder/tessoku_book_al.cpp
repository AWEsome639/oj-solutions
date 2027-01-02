
#include <bits/stdc++.h>
using namespace std;
int main(){int D,N;if(scanf("%d %d",&D,&N)!=2)return 0;
vector<int> lim(D+1,24);
for(int i=0;i<N;i++){int L,R,H;scanf("%d %d %d",&L,&R,&H);for(int d=L;d<=R;d++)lim[d]=min(lim[d],H);}
long long s=0;for(int d=1;d<=D;d++)s+=lim[d];printf("%lld\n",s);return 0;}
