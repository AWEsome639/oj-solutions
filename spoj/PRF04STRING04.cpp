#include <bits/stdc++.h>
using namespace std;
int main(){string s;if(!getline(cin,s))return 0;while(!s.empty()&&(s.back()=='\r'||s.back()=='\n'))s.pop_back();string out;bool tokspace=false;for(char c: s){ if(isspace((unsigned char)c)){ if(!out.empty()) tokspace=true; } else { if(tokspace){ out.push_back(' '); tokspace=false; } out.push_back(c); } } cout<<out<<"\n";return 0;}
