#include <cstdio>
#include <vector>
int main(){int R,C,D;if(scanf("%d %d %d",&R,&C,&D)!=3)return 0;std::vector<std::vector<int>> a(R+1,std::vector<int>(C+1));
for(int i=1;i<=R;i++)for(int j=1;j<=C;j++)scanf("%d",&a[i][j]);
int ans=0;for(int i=1;i<=R;i++)for(int j=1;j<=C;j++){int m=(i-1)+(j-1);if(m<=D&&((D-m)%2==0))if(a[i][j]>ans)ans=a[i][j];}
printf("%d\n",ans);return 0;}