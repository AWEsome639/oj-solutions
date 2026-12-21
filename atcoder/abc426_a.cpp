#include <bits/stdc++.h>
using namespace std;
int main(){string X,Y;cin>>X>>Y;auto rk=[](const string&s){return s=="Ocelot"?0:(s=="Serval"?1:2);};cout<<(rk(X)>=rk(Y)?"Yes":"No")<<"\n";return 0;}
