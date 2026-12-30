#include <cstdio>
#include <vector>
using namespace std;
int main(){int n;if(scanf("%d",&n)!=1)return 0;
vector<int> t(n);int tot=0;
for(int i=0;i<n;i++){scanf("%d",&t[i]);tot+=t[i];}
vector<char> can(tot/2+1,0);can[0]=1;
for(int i=0;i<n;i++){for(int s=tot/2;s>=t[i];s--)if(can[s-t[i]])can[s]=1;}
int best=0;
for(int s=tot/2;s>=0;s--)if(can[s]){best=s;break;}
printf("%d\n",tot-best);
return 0;}
