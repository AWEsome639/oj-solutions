#include <cstdio>
#include <vector>
using namespace std;
int spf[100005];bool bad[100005];bool used[100005];
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;
for(int i=2;i<=100000;i++)spf[i]=i;
for(int i=2;(long long)i*i<=100000;i++)if(spf[i]==i)for(int j=i*i;j<=100000;j+=i)if(spf[j]==j)spf[j]=i;
for(int i=0;i<n;i++){int a;if(scanf("%d",&a)!=1)return 0;while(a>1){int p=spf[a];while(a%p==0)a/=p;used[p]=true;}}
for(int p=2;p<=100000;p++)if(used[p])for(int j=p;j<=m;j+=p)bad[j]=true;
vector<int> ans;for(int i=1;i<=m;i++)if(!bad[i])ans.push_back(i);
printf("%d\n",(int)ans.size());for(size_t i=0;i<ans.size();i++)printf("%d\n",ans[i]);
return 0;}
