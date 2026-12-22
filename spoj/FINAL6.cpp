#include <bits/stdc++.h>
using namespace std;
int main(){string s;if(!(cin>>s))return 0;size_t e=s.find('e');string man=s.substr(0,e);int B=atoi(s.substr(e+1).c_str());string digits;for(char c:man)if(c!='.')digits.push_back(c);int pt=1+B;string out;if(pt>=(int)digits.size()){out=digits+string(pt-digits.size(),'0');}else{out=digits.substr(0,pt)+"."+digits.substr(pt);size_t z=out.find_last_not_of('0');if(out[z]=='.')z--;out=out.substr(0,z+1);}size_t f=out.find_first_not_of('0');if(f==string::npos)out="0";else if(f>0&&out[f]!='.')out=out.substr(f);cout<<out<<"\n";return 0;}
