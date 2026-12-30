#include <string>
#include <iostream>
using namespace std;
int main(){string s;int c=0;while(cin>>s){if(s.find('r')!=string::npos)c++;}printf("%d\n",c);return 0;}
