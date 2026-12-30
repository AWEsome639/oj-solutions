#include <cstdio>
#include <string>
#include <iostream>
using namespace std;
int main(){string s;if(!(cin>>s))return 0;string t="keyence";int n=s.size();bool ok=false;if(n>=7){for(int k=0;k<=7;k++){if(k>n)break;if(s.substr(0,k)!=t.substr(0,k))continue;if(s.substr(n-(7-k))!=t.substr(k))continue;ok=true;break;}}printf(ok?"YES\n":"NO\n");return 0;}
