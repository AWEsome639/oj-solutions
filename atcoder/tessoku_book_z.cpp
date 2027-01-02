#include <cstdio>
int main(){int MAXV=300005;static char comp[300005];comp[0]=comp[1]=0;for(int i=2;i<MAXV;i++){if(!comp[i]){for(long long j=(long long)i*i;j<MAXV;j+=i)comp[j]=1;}}int q;scanf("%d",&q);while(q--){int x;scanf("%d",&x);printf(comp[x]?"No\n":"Yes\n");}return 0;}
