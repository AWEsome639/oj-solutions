#include <iostream>
using namespace std;
int main(){long long a,b;cin>>a>>b;for(long long g=b;g>=1;g--){if(b/g-(a-1)/g>=2){cout<<g<<endl;return 0;}}cout<<1<<endl;}
