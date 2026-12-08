#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <algorithm>
using namespace std;
int N;static char op[16];
static void solve(int idx,long long acc,long long cur,int sign){
 // cur: 当前正在累积的数（含空格拼接），sign: 它前面的符号
 if(idx>N){
  if(acc+sign*cur==0){
   for(int i=1;i<N;i++)printf("%d%c",i,op[i]);
   printf("%d\n",N);}
  return;}
 for(int k=0;k<3;k++){
  if(k==0){ // 空格：拼接
   op[idx-1]=' ';
   solve(idx+1,acc,cur*10+idx,sign);}
  else if(k==1){ // +
   op[idx-1]='+';
   solve(idx+1,acc+sign*cur,idx,1);}
  else{ // -
   op[idx-1]='-';
   solve(idx+1,acc+sign*cur,idx,-1);}}
}
int main(){scanf("%d",&N);solve(2,0,1,1);}
