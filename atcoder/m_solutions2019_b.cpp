#include <cstdio>
#include <string>
int main(){char buf[32];if(scanf("%s",buf)!=1) return 0;
 std::string s=buf;int o=0;
 for(char c:s) if(c=='o') o++;
 int total=o+(15-(int)s.size());
 printf(total>=8?"YES\n":"NO\n");}
