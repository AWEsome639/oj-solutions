#include <bits/stdc++.h>
using namespace std;
int main(){string s,t;cin>>s>>t;bool ok=true;for(int i=1;i<(int)s.size();i++){if(isupper((unsigned char)s[i])&&t.find(s[i-1])==string::npos)ok=false;}cout<<(ok?"Yes":"No")<<"\n";return 0;}
