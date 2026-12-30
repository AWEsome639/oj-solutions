#include <cstdio>
#include <string>
#include <iostream>
int main(){std::string s;std::cin>>s;for(char c:s){if(c=='O'||c=='D')putchar('0');else if(c=='I')putchar('1');else if(c=='Z')putchar('2');else if(c=='S')putchar('5');else if(c=='B')putchar('8');else putchar(c);}putchar('\n');return 0;}
