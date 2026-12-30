#include <iostream>
#include <string>
using namespace std;
int main(){string s;cin>>s;size_t p=s.find('C');if(p!=string::npos&&s.find('F',p+1)!=string::npos)cout<<"Yes"<<endl;else cout<<"No"<<endl;}
