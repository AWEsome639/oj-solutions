#include <cstdio>
#include <set>
int main(){int n;if(scanf("%d",&n)!=1)return 0;std::set<int>s;
 for(int i=0;i<n;i++){int a;scanf("%d",&a);s.insert(a);}
 std::set<int>::iterator it=s.end();--it;--it;printf("%d\n",*it);return 0;}
