#include <bits/stdc++.h>
using namespace std;
int main(){string s;cin>>s;bool h[26]={0};for(char c:s)h[c-'a']=1;for(int i=0;i<26;i++)if(!h[i]){cout<<char('a'+i)<<"\n";return 0;}}
