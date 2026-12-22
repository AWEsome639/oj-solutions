#include <bits/stdc++.h>
using namespace std;
int main(){string s;if(cin>>s){}else return 0;int f[10]={1,1,2,6,24,120,720,5040,40320,362880};long long sum=0;for(char c:s)sum+=f[c-'0'];printf("%lld\n",sum);return 0;}
