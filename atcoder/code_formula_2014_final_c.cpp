#include <cstdio>
#include <set>
#include <string>
#include <iostream>
int main(){std::string s;for(int t=0;t<3&&s.empty();t++)std::getline(std::cin,s);std::set<std::string> st;int i=0,n=s.size();while(i<n){if(s[i]=='@'&&i+1<n&&s[i+1]>='a'&&s[i+1]<='z'){int j=i+1;while(j<n&&s[j]>='a'&&s[j]<='z')j++;st.insert(s.substr(i+1,j-i-1));i=j;}else i++;}for(std::set<std::string>::iterator it=st.begin();it!=st.end();++it)printf("%s\n",it->c_str());return 0;}
