#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
string s; if(!(cin>>s)) return 0;
int cur=0,mx=0;
for(char c: s){ if(c=='(') cur++; else cur--; if(cur>mx) mx=cur; }
cout<<mx<<'\n';
return 0;}
