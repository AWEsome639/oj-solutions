#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
static int st[200005];int top=0;
while(n--){int op;scanf("%d",&op);
 if(op==0){int x;scanf("%d",&x);int v=(top>0&&st[top-1]>x)?st[top-1]:x;st[top++]=v;}
 else if(op==1){if(top>0)top--;}
 else printf("%d\n",top>0?st[top-1]:0);}
return 0;}
