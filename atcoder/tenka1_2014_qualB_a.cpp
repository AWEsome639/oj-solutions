#include <iostream>
#include <string>
using namespace std;
int main(){string s;cin>>s;size_t p=s.find("HAGIYA");if(p!=string::npos) s.replace(p,6,"HAGIXILE");cout<<s<<endl;}
