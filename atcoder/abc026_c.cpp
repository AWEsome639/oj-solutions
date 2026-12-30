#include <cstdio>
#include <vector>
using namespace std;
vector<vector<int> > ch;
long long f(int v){
 if(ch[v].empty())return 1;
 long long mx=0,mn=1LL<<60;
 for(size_t i=0;i<ch[v].size();i++){long long s=f(ch[v][i]);if(s>mx)mx=s;if(s<mn)mn=s;}
 return mx+mn+1;}
int main(){int n;if(scanf("%d",&n)!=1)return 0;
ch.assign(n,vector<int>());
for(int i=1;i<n;i++){int b;scanf("%d",&b);ch[b-1].push_back(i);}
printf("%lld\n",f(0));
return 0;}
