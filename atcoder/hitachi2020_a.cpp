#include <cstdio>
#include <string>
int main(){char buf[16];if(scanf("%s",buf)!=1) return 0;
 std::string s=buf;
 if(s.size()%2){printf("No\n");return 0;}
 for(size_t i=0;i<s.size();i+=2) if(!(s[i]=='h'&&s[i+1]=='i')){printf("No\n");return 0;}
 printf("Yes\n");}
