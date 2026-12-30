#include <cstdio>
#include <set>
using namespace std;
int main(){int L,Q;if(scanf("%d %d",&L,&Q)!=2)return 0;
set<int> s;s.insert(0);s.insert(L);
while(Q--){int c,x;scanf("%d %d",&c,&x);
 if(c==1)s.insert(x);
 else{set<int>::iterator it=s.lower_bound(x);int r=*it;--it;int l=*it;printf("%d\n",r-l);}}
return 0;}
