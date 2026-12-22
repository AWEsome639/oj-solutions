#include <bits/stdc++.h>
using namespace std;
int main(){string S;if(!(cin>>S))return 0;int cnt[26]={0};for(char c:S)cnt[c-'a']++;int mx=0;for(int i=0;i<26;i++)if(cnt[i]>mx)mx=cnt[i];string out;out.reserve(S.size());for(char c:S)if(cnt[c-'a']<mx)out+=c;cout<<out<<"\n";return 0;}
