#include <bits/stdc++.h>
using namespace std;
int main(){string s;if(!getline(cin,s))return 0;while(!s.empty()&&(s.back()=='\r'||s.back()=='\n'))s.pop_back();size_t e=s.size();while(e>0&&isspace((unsigned char)s[e-1]))e--;cout<<s.substr(0,e)<<"\n";return 0;}
