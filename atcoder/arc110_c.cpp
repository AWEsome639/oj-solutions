#include <cstdio>
#include <vector>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
std::vector<int> p(n+1),pos(n+1);
for(int i=1;i<=n;i++){scanf("%d",&p[i]);pos[p[i]]=i;}
std::vector<int> used(n+2,0),out;
bool ok=true;
for(int v=1;v<=n&&ok;v++){
  int q=pos[v];
  if(q<v){ok=false;break;}
  for(int j=q-1;j>=v;j--){
    if(used[j]){ok=false;break;}
    used[j]=1;out.push_back(j);
    int x=p[j],y=p[j+1];
    p[j]=y;p[j+1]=x;pos[y]=j;pos[x]=j+1;
  }
}
for(int i=1;i<=n&&ok;i++)if(p[i]!=i)ok=false;
if(!ok||(int)out.size()!=n-1){printf("-1\n");return 0;}
for(int i=0;i<(int)out.size();i++)printf("%d\n",out[i]);
return 0;}
