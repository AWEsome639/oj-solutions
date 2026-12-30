#include <cstdio>
#include <string>
int main(){char buf[4];if(scanf("%s",buf)!=1) return 0;
 std::string left="QWERTYASDFGHZXCVB";
 printf(left.find(buf[0])!=std::string::npos?"Left\n":"Right\n");}
