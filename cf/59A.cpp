#include <bits/stdc++.h>
using namespace std;
int main(){string s;cin>>s;int up=0;for(char c:s)if(isupper(c))up++;if(up>(int)s.size()-up){for(char&c:s)c=toupper(c);}else{for(char&c:s)c=tolower(c);}cout<<s<<"\n";return 0;}
