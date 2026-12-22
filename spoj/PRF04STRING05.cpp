#include <bits/stdc++.h>
using namespace std;
int main(){string s;if(!getline(cin,s))return 0;while(!s.empty()&&(s.back()=='\r'||s.back()=='\n'))s.pop_back();cout<<s.substr(0,min((size_t)10,s.size()))<<"\n";return 0;}
