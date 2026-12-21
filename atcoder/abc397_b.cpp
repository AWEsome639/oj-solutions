#include <bits/stdc++.h>
using namespace std;
int main(){string s;cin>>s;int pos=0;for(char c:s){char want=(pos%2==0)?'i':'o';while(want!=c){pos++;want=(pos%2==0)?'i':'o';}pos++;}if(pos%2==1)pos++;cout<<pos-(int)s.size()<<"\n";return 0;}
