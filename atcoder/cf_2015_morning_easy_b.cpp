#include <cstdio>
int main(){int n;char s[205];if(scanf("%d %s",&n,s)!=2)return 0;if(n%2){printf("-1\n");return 0;}int h=n/2,c=0;for(int i=0;i<h;i++)if(s[i]!=s[i+h])c++;printf("%d\n",c);return 0;}
