#include <iostream>
#include <string>
using namespace std;
int main(){string s;getline(cin,s);if(s.empty())getline(cin,s);string r;bool sp=false;for(char c:s){if(c==' '){if(!sp){r+=',';sp=true;}}else{r+=c;sp=false;}}cout<<r<<endl;}
