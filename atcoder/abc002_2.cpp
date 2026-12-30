#include <cstdio>
#include <string>
#include <iostream>
int main(){std::string s;std::cin>>s;for(char c:s){if(c=='a'||c=='i'||c=='u'||c=='e'||c=='o')continue;putchar(c);}putchar('\n');return 0;}
