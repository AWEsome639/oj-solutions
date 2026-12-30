#include <iostream>
#include <vector>
#include <string>
using namespace std;
int main(){int a,b;if(!(cin>>a>>b))return 0;int st[11];for(int i=0;i<11;i++)st[i]=2;
for(int i=0;i<a;i++){int p;cin>>p;st[p]=0;}
for(int i=0;i<b;i++){int p;cin>>p;st[p]=1;}
int rows[4][4]={{7,8,9,0},{4,5,6,-1},{2,3,-1,-1},{1,-1,-1,-1}};
int len[4]={4,3,2,1};
for(int r=0;r<4;r++){string line;for(int c=0;c<len[r];c++){if(c)line+=" ";int p=rows[r][c];line+= st[p]==0?'.':(st[p]==1?'o':'x');}cout<<string(r,' ')<<line<<endl;}}
