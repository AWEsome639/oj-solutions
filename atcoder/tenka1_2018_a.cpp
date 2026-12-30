#include <cstdio>
#include <string>
#include <algorithm>
int main(){char buf[16];if(scanf("%s",buf)!=1) return 0;
 std::string s=buf;
 if(s.size()==3) std::reverse(s.begin(),s.end());
 printf("%s\n",s.c_str());}
