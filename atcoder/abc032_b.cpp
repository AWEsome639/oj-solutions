#include <cstdio>
#include <set>
#include <string>
#include <iostream>
int main(){std::string s;std::cin>>s;int k;std::cin>>k;int n=s.size();if(k>n){printf("0\n");return 0;}std::set<std::string> st;for(int i=0;i+k<=n;i++)st.insert(s.substr(i,k));printf("%d\n",(int)st.size());return 0;}
