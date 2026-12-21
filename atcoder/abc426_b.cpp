#include <bits/stdc++.h>
using namespace std;
int main(){string s;cin>>s;int c[26]={0};for(char ch:s)c[ch-'a']++;for(int i=0;i<26;i++)if(c[i]==1){cout<<char('a'+i)<<"\n";return 0;}return 0;}
