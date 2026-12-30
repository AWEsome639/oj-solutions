#include <cstdio>
#include <string>
int main(){int n;char buf[128];if(scanf("%d %s",&n,buf)!=2) return 0;
 std::string s=buf;int r=0,b=0;
 for(char c:s){if(c=='R')r++;else b++;}
 printf(r>b?"Yes\n":"No\n");}
