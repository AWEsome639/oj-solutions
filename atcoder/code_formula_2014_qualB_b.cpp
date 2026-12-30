#include <cstdio>
#include <string>
#include <iostream>
using namespace std;
int main(){string s;if(!(cin>>s))return 0;long long odd=0,even=0;int n=s.size();for(int i=0;i<n;i++){int pos=n-i;int d=s[i]-'0';if(pos%2==1)odd+=d;else even+=d;}printf("%lld %lld\n",even,odd);return 0;}
