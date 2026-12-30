#include <cstdio>
#include <string>
#include <iostream>
int main(){std::string s;std::cin>>s;int p[4];for(int i=0;i<4;i++)scanf("%d",&p[i]);int n=s.size();for(int i=0;i<=n;i++){for(int j=0;j<4;j++)if(p[j]==i)putchar('"');if(i<n)putchar(s[i]);}putchar('\n');return 0;}
