#include <bits/stdc++.h>
using namespace std;
int main(){string s;if(!getline(cin,s))return 0;while(!s.empty()&&(s.back()=='\r'||s.back()=='\n'))s.pop_back();size_t i=0;while(i<s.size()&&isspace((unsigned char)s[i]))i++;cout<<s.substr(i)<<"\n";return 0;}
