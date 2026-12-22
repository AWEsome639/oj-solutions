#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(0);string a,b;if(!(cin>>a>>b))return 0;int i=(int)a.size()-1,j=(int)b.size()-1,carry=0;string res;res.reserve(max(a.size(),b.size())+2);while(i>=0||j>=0||carry){int s=carry;if(i>=0)s+=a[i--]-'0';if(j>=0)s+=b[j--]-'0';res.push_back(char('0'+s%10));carry=s/10;}while(res.size()>1&&res.back()=='0')res.pop_back();reverse(res.begin(),res.end());cout<<res<<"\n";return 0;}
