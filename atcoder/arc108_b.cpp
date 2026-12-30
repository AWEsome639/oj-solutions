#include <cstdio>
int main(){int n;scanf("%d",&n);char s[200005];scanf("%s",s);char st[200005];int top=0;for(int i=0;i<n;i++){st[top++]=s[i];if(top>=3&&st[top-3]=='f'&&st[top-2]=='o'&&st[top-1]=='x')top-=3;}printf("%d\n",top);return 0;}
