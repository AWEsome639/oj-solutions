#include <cstdio>
#include <string>
#include <iostream>
int main(){std::string s;std::cin>>s;std::string prev="",cur="";int ans=0;for(char c:s){cur+=c;if(cur!=prev){ans++;prev=cur;cur="";}}printf("%d\n",ans);return 0;}
