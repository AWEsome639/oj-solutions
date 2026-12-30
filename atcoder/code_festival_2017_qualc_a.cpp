#include <cstdio>
#include <string>
int main(){char buf[16];if(scanf("%s",buf)!=1) return 0;
 std::string s=buf;
 for(size_t i=0;i+1<s.size();i++) if(s[i]=='A'&&s[i+1]=='C'){printf("Yes\n");return 0;}
 printf("No\n");}
