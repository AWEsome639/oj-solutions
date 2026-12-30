#include <iostream>
#include <vector>
using namespace std;
int main(){int n;cin>>n;vector<char> isp(10005,1);isp[0]=isp[1]=0;for(int i=2;i<=10000;i++)if(isp[i])for(int j=i*i;j<=10000;j+=i)isp[j]=0;int c=0;for(int i=2;i<n;i++)if(isp[i])c++;cout<<c<<endl;}
