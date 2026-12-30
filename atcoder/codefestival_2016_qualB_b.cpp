#include <iostream>
#include <string>
using namespace std;
int main(){int n,a,b;cin>>n>>a>>b;string s;cin>>s;int pass=0,bc=0;for(int i=0;i<n;i++){char c=s[i];if(c=='a'){if(pass<a+b){pass++;cout<<"Yes"<<endl;}else cout<<"No"<<endl;}else if(c=='b'){if(pass<a+b&&bc<b){pass++;bc++;cout<<"Yes"<<endl;}else cout<<"No"<<endl;}else cout<<"No"<<endl;}}
