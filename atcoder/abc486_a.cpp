#include <cstdio>
int main(){int n;char s[128];scanf("%d %127s",&n,s);
for(int i=0;i<n;i++){if(i)putchar(' ');
if(s[i]=='A')printf("Alpha");else if(s[i]=='B')printf("Bravo");else printf("Charlie");}
putchar('\n');return 0;}
