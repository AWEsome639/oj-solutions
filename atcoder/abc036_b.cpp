#include <cstdio>
int main(){int n;char s[55][55];if(scanf("%d",&n)!=1)return 0;
 for(int i=0;i<n;i++)scanf("%s",s[i]);
 for(int j=0;j<n;j++){for(int i=n-1;i>=0;i--)putchar(s[i][j]);putchar('\n');}
 return 0;}
