#include <iostream>
using namespace std;
int main(){int n;cin>>n;long long ans=-1;for(int i=0;i<n;i++){long long a,b;cin>>a>>b;long long v=a+b;if(ans<0||v<ans)ans=v;}cout<<ans<<endl;}
