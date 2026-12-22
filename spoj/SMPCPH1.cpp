#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(0);int n;if(!(cin>>n))return 0;string s;cin>>s;int m;cin>>m;string line;getline(cin,line);char mp[256];for(int i=0;i<256;i++)mp[i]=(char)i;for(int i=0;i<n;i++)mp[(unsigned char)s[i]]=s[(i+1)%n];while(m--){if(!getline(cin,line))break;while(!line.empty()&&line.back()=='\r')line.pop_back();string out;out.reserve(line.size());for(char c:line)out.push_back(c==' '?' ':mp[(unsigned char)c]);while(!out.empty()&&out.back()==' ')out.pop_back();cout<<out<<"\n";}return 0;}
