#include <bits/stdc++.h>
using namespace std;
int main(){string s;cin>>s;int n=s.size();long long x=s[n-1]-'0';for(int i=n-2;i>=0;i--){int d=s[i]-'0';int cur=x%10;int delta=(d-cur+10)%10;x+=delta;}cout<<(n+x)<<"\n";return 0;}
