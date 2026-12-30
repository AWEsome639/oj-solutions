#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int t[200005],x[200005];int need[200005];char act[200005];
int main(){int n;scanf("%d",&n);for(int i=0;i<n;i++)scanf("%d %d",&t[i],&x[i]);
 for(int i=n-1;i>=0;i--){if(t[i]==2)need[x[i]]++;else{if(need[x[i]]>0){need[x[i]]--;act[i]=1;}else act[i]=0;}}
 for(int i=1;i<=n;i++)if(need[i]>0){puts("-1");return 0;}
 int cur=0,K=0;bool ok=true;
 for(int i=0;i<n;i++){
  if(t[i]==1&&act[i])cur++;
  else if(t[i]==2){if(cur<=0){ok=false;break;}cur--;}
  K=max(K,cur);
 }
 if(!ok){puts("-1");return 0;}
 printf("%d\n",K);
 bool first=true;
 for(int i=0;i<n;i++)if(t[i]==1){printf("%s%d",first?"":" ",(int)act[i]);first=false;}
 printf("\n");return 0;}
