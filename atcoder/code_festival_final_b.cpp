#include <iostream>
#include <string>
using namespace std;
int main(){string s;cin>>s;long long r=0;for(size_t i=0;i<s.size();i++){int d=s[i]-'0';if(i%2==0)r+=d;else r-=d;}cout<<r<<endl;}
