#include <cstdio>
#include <cstring>
#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <cmath>
using namespace std;
typedef long long ll;

int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N;ll K;cin>>N>>K;
 while(N--){string s;cin>>s; long long S=0;
  for(size_t i=0;i<s.size();i++)S+=s[i]-'a'+1;
  if(S%2==1){ if(K%2==0)cout<<s<<"\n"; else {string r(s.rbegin(),s.rend());cout<<r<<"\n";} continue; }
  if(s.size()%2==0){ ll k=K%26; string r=s;
   for(size_t i=0;i<r.size();i++)r[i]=(char)('a'+(r[i]-'a'+k)%26);
   cout<<r<<"\n"; continue; }
  if(K==1){ string r=s; for(size_t i=0;i<r.size();i++)r[i]=(char)('a'+(r[i]-'a'+1)%26); cout<<r<<"\n"; continue; }
  string t=s; for(size_t i=0;i<t.size();i++)t[i]=(char)('a'+(t[i]-'a'+1)%26);
  ll m=(K-1)%2;
  if(m==0)cout<<t<<"\n"; else {string r(t.rbegin(),t.rend());cout<<r<<"\n";}}
 return 0;}
