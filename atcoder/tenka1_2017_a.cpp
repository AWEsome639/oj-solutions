#include <cstdio>
#include <string>
int main(){char buf[16];if(scanf("%s",buf)!=1) return 0;
 std::string s=buf;int c=0;for(char ch:s) if(ch=='1') c++;
 printf("%d\n",c);}
