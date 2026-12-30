#include <cstdio>
#include <string>
int main(){char buf[16];if(scanf("%s",buf)!=1) return 0;
 std::string s=buf;
 printf(s.compare(0,4,"YAKI")==0?"Yes\n":"No\n");}
