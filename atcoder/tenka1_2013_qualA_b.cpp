#include <iostream>
using namespace std;
int main(){int n;cin>>n;int c=0;for(int i=0;i<n;i++){int s=0;for(int j=0;j<5;j++){int v;cin>>v;s+=v;}if(s<20)c++;}cout<<c<<endl;}
