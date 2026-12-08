#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <algorithm>
using namespace std;
int main(){long long n;string s;cin>>n>>s;
 for(size_t i=0;i<s.size();i++)s[i]=(char)('a'+(s[i]-'a'+n)%26);
 cout<<s<<endl;}
