#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;cin>>N;vector<int>cnt(26,0);
for(int i=0;i<N;i++){string s;cin>>s;cnt[s[0]-'a']++;}
cout<<*max_element(cnt.begin(),cnt.end())<<"\n";return 0;}
