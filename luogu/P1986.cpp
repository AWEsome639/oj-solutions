#include <cstdio>
#include <algorithm>
struct Iv{int a,b,c;};
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;static Iv v[30005];for(int i=0;i<m;i++)scanf("%d %d %d",&v[i].a,&v[i].b,&v[i].c);
std::sort(v,v+m,[](const Iv&x,const Iv&y){return x.b<y.b;});
static bool on[30005];int total=0;
for(int i=0;i<m;i++){int cnt=0;for(int p=v[i].a;p<=v[i].b;p++)if(on[p])cnt++;
 int need=v[i].c-cnt;
 for(int p=v[i].b;p>=v[i].a&&need>0;p--)if(!on[p]){on[p]=true;total++;need--;}}
printf("%d\n",total);return 0;}
