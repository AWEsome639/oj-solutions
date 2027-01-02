#include <cstdio>
#include <vector>
int main(){int n,a,b;scanf("%d %d %d",&n,&a,&b);
std::vector<char> w(n+1,0);
for(int i=1;i<=n;i++){char v=0;if(i-a>=0&&!w[i-a])v=1;if(i-b>=0&&!w[i-b])v=1;w[i]=v;}
printf(w[n]?"First\n":"Second\n");return 0;}
