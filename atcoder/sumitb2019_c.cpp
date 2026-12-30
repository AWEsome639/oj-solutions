#include <iostream>
#include <vector>
using namespace std;
int main(){int x;cin>>x;vector<char> dp(x+1,0);dp[0]=1;for(int p=100;p<=105;p++)for(int i=p;i<=x;i++)if(dp[i-p])dp[i]=1;cout<<(int)dp[x]<<endl;}
