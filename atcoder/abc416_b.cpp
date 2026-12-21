#include <bits/stdc++.h>
using namespace std;
int main(){string s;cin>>s;string t=s;for(int i=0;i<(int)s.size();i++){if(s[i]=='.'&&(i==0||s[i-1]=='#'))t[i]='o';}cout<<t<<"\n";return 0;}
