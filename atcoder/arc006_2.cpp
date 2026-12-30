#include <cstdio>
#include <string>
#include <iostream>
using namespace std;
int main(){int n,L;if(scanf("%d %d",&n,&L)!=2)return 0;
string dummy;getline(cin,dummy);
string rows[25],last;
for(int i=0;i<L;i++)getline(cin,rows[i]);
getline(cin,last);
int col=-1;
for(size_t i=0;i<last.size();i++)if(last[i]=='o')col=(int)i;
if(col<0){printf("1\n");return 0;}
int k=col/2;
for(int r=L-1;r>=0;r--){
 if(k>0&&(int)rows[r].size()>2*k-1&&rows[r][2*k-1]=='-')k--;
 else if(k<n-1&&(int)rows[r].size()>2*k+1&&rows[r][2*k+1]=='-')k++;
}
printf("%d\n",k+1);
return 0;}
