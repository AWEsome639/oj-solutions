#include <cstdio>
#include <set>
int main(){int n;if(scanf("%d",&n)!=1)return 0;int a,b,k;
 scanf("%d %d",&a,&b);scanf("%d",&k);std::set<int>s;s.insert(a);s.insert(b);
 bool ok=(a!=b);
 for(int i=0;i<k;i++){int p;scanf("%d",&p);if(!s.insert(p).second)ok=false;}
 printf("%s\n",ok?"YES":"NO");return 0;}
