#include <cstdio>
#include <vector>
int main(){int n;if(scanf("%d",&n)!=1) return 0;
 std::vector<char> seen(100002,0);int u=0;
 for(int i=0;i<n;i++){int a;scanf("%d",&a);if(!seen[a]){seen[a]=1;u++;}}
 printf("%d\n",n-u);}
