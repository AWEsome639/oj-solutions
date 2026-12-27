#include <bits/stdc++.h>
using namespace std;
int val(char c){switch(c){case 'I':return 1;case 'V':return 5;case 'X':return 10;case 'L':return 50;case 'C':return 100;case 'D':return 500;case 'M':return 1000;}return 0;}
int main(){int K;if(!(cin>>K))return 0;for(int i=1;i<=K;i++){string s;cin>>s;int ans=0;for(int j=0;j<(int)s.size();j++){if(j+1<(int)s.size()&&val(s[j])<val(s[j+1]))ans-=val(s[j]);else ans+=val(s[j]);}cout<<"Case #"<<i<<": "<<ans<<"\n";}return 0;}
