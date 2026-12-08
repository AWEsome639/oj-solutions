#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
int maxS=-1,maxZ=-1,idMaxS=-1,idMaxZ=-1;
for(int i=1;i<=n;i++){int s,z;scanf("%d %d",&s,&z);if(s>maxS){maxS=s;idMaxS=i;}if(z>maxZ){maxZ=z;idMaxZ=i;}}
printf("%s\n",(idMaxS==idMaxZ)?"NIE":"TAK");return 0;}
