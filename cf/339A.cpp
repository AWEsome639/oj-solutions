#include <bits/stdc++.h>
using namespace std;
int main(){string s;cin>>s;vector<int> v;for(char c:s)if(c>='0'&&c<='9')v.push_back(c-'0');sort(v.begin(),v.end());for(size_t i=0;i<v.size();i++){if(i)cout<<"+";cout<<v[i];}cout<<"\n";return 0;}
