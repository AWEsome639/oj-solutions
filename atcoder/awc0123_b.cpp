#include <cstdio>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N;cin>>N;string s;cin>>s;
 vector<int>pos;
 for(int i=0;i<N;i++)if(s[i]=='o')pos.push_back(i);
 int ans=1;if(!pos.empty())ans=(int)pos.size();else ans=0;
 for(int K=1;K<=N;K++){int c=0;for(int i=0;i<N;i+=K)if(s[i]=='o')c++;if(c>ans)ans=c;}
 cout<<ans<<endl;return 0;}
