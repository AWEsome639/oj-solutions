#include <iostream>
using namespace std;
int main(){int n;long long k;cin>>n>>k;long long s=0;int ans=0;for(int i=1;i<=n;i++){long long a;cin>>a;s+=a;if(ans==0&&s>=k)ans=i;}cout<<ans<<endl;}
