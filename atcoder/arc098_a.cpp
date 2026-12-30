#include <cstdio>
#include <string>
#include <iostream>
using namespace std;
int main(){int n;string s;if(scanf("%d",&n)!=1)return 0;if(!(cin>>s))return 0;long long totE=0;for(char ch:s)if(ch=='E')totE++;long long best=-1,west=0,east=totE;for(int i=0;i<n;i++){if(s[i]=='E')east--;long long cost=west+east;if(best<0||cost<best)best=cost;if(s[i]=='W')west++;}printf("%lld\n",best);return 0;}
