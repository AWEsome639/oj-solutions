#include<iostream>
#include<cstdio>
#include<cstring>
#include<ctype.h>
#include<string>
#include<sstream>
using namespace std;
unsigned in(){
 string s,w;getline(cin,s);unsigned x=0;istringstream q(s);
 while(q>>w){x*=10;switch(w[0]){case'O':x+=w[1]=='N';break;case'E':x+=8;break;case'N':x+=9;break;case'T':x+=2+(w[1]=='H');break;case'F':x+=4+(w[1]=='I');break;case'S':x+=6+(w[1]=='E');}}
 return x;
}
string T[]={
"- m mm mmm !iv","- c cc ccc cd d dc dcc dccc cm","- x xx xxx xl l lx lxx lxxx xc",
"- !M !MM !MMM iv v vi vii viii ix","- !C !CC !CCC !CD !D !DC !DCC !DCCC !CM",
"- !X !XX !XXX !XL !L !LX !LXX !LXXX !XC","- M MM MMM !IV !V !VI !VII !VIII !IX",
"- C CC CCC CD D DC DCC DCCC CM","- X XX XXX XL L LX LXX LXXX XC","- I II III IV V VI VII VIII IX"};
int main(){
 int n=in();
 while(n--){
  unsigned x=in();unsigned p=1000000000;
  string a,b;
  for(int d=0;d<10;d++){
   int z=x/p;x%=p;p/=10;
   istringstream q(T[d]);string t;int e=0;
   while(q>>t){if(e==z){
    if(t!="-"){if(t[0]=='!'){a+=string(t.size()-1,'_');b+=t.substr(1);}else{a+=string(t.size(),' ');b+=t;}}
    break;
   }e++;}
  }
  puts(a.c_str());puts(b.c_str());
 }
}
