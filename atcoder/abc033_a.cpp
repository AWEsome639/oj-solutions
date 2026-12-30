#include <cstdio>
#include <string>
#include <iostream>
#include <algorithm>
using namespace std;
int main(){string s;if(!(cin>>s))return 0;bool same=true;for(char c:s)if(c!=s[0])same=false;cout<<(same?"SAME":"DIFFERENT")<<"\n";return 0;}
