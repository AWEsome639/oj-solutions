#include <cstdio>
#include <string>
#include <iostream>
using namespace std;
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;long long odd=0,even=0;for(int i=0;i<n;i++){string s;if(!(cin>>s))return 0;int c=0;for(char ch:s)if(ch=='1')c++;if(c%2)odd++;else even++;}printf("%lld\n",odd*even);return 0;}
