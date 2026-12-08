#include <cstdio>
#include <cstring>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
static int L[100005],R[100005];static bool del[100005];
memset(L,0,sizeof(L));memset(R,0,sizeof(R));memset(del,0,sizeof(del));
L[1]=0;R[1]=0;
for(int i=2;i<=n;i++){int k,p;if(scanf("%d %d",&k,&p)!=2)return 0;
 if(p==0){int nx=R[k];R[k]=i;L[i]=k;R[i]=nx;if(nx)L[nx]=i;}
 else{int pv=L[k];L[k]=i;R[i]=k;L[i]=pv;if(pv)R[pv]=i;}}
int m;if(scanf("%d",&m)!=1)return 0;
while(m--){int x;scanf("%d",&x);if(del[x])continue;del[x]=true;
 int pv=L[x],nx=R[x];if(pv)R[pv]=nx;if(nx)L[nx]=pv;}
int head=0;for(int i=1;i<=n;i++)if(!del[i]&&L[i]==0){head=i;break;}
if(head==0){printf("\n");return 0;}
bool first=true;for(int cur=head;cur;cur=R[cur]){if(!first)printf(" ");printf("%d",cur);first=false;}
printf("\n");return 0;}
