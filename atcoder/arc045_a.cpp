#include <cstdio>
#include <string>
#include <iostream>
#include <sstream>
int main(){std::string line;getline(std::cin,line);std::istringstream is(line);std::string w;int first=1;while(is>>w){if(!first)putchar(' ');first=0;if(w=="Left")putchar('<');else if(w=="Right")putchar('>');else putchar('A');}putchar('\n');return 0;}
