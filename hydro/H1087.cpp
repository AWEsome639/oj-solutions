#include <iostream>
using namespace std;
int add(int a,int b){while(b){int c=(a&b)<<1;a^=b;b=c;}return a;}
int sub(int a,int b){return add(a,add(~b,1));}
int mul(int a,int b){int r=0;while(b){if(b&1)r=add(r,a);a<<=1;b>>=1;}return r;}
int main(){int a,b;cin>>a>>b;cout<<add(a,b)<<" "<<sub(a,b)<<" "<<mul(a,b)<<"\n";return 0;}
