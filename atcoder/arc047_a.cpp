#include <cstdio>
#include <string>
#include <iostream>
using namespace std;
int main(){int n;long long l;if(scanf("%d %lld",&n,&l)!=2)return 0;string s;if(!(cin>>s))return 0;long long cur=1,crash=0;for(char c:s){if(c=='+'){cur++;if(cur>l){crash++;cur=1;}}else cur--;}printf("%lld\n",crash);return 0;}
