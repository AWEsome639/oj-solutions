#include <iostream>
#include <vector>
using namespace std;
int main(){int n,k;cin>>n>>k;vector<int> cnt(n+2,0);for(int i=0;i<n;i++){int a;cin>>a;if(a<=n+1)cnt[a]++;}long long b=k,ans=0;for(int x=0;x<=n;x++){if(cnt[x]<b)b=cnt[x];if(b==0)break;ans+=b;}cout<<ans<<endl;}
