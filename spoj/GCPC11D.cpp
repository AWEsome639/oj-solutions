#include <cstdio>
#include <cstring>
#include <vector>
#include <string>
#include <iostream>
using namespace std;
static const int L[6][4]={{1,2,3,4},{7,8,9,10},{0,3,6,10},{0,2,5,7},{11,8,5,1},{11,9,6,4}};
int pos[12], fixedv[12]; bool used[13];
bool okPart(){
  for(int l=0;l<6;l++){int s=0,c=0;
    for(int k=0;k<4;k++){int p=L[l][k]; if(pos[p]){s+=pos[p];c++;}}
    if(s>26) return false;
    if(c==4&&s!=26) return false;
    if(c<4&&s+(4-c)*12<26) return false;
  }
  return true;
}
bool dfs(int i){
  if(i==12) return true;
  if(fixedv[i]){ pos[i]=fixedv[i]; bool r=okPart()&&dfs(i+1); if(!r) pos[i]=0; return r; }
  for(int v=1;v<=12;v++){
    if(used[v]) continue;
    pos[i]=v; used[v]=true;
    if(okPart()&&dfs(i+1)) return true;
    used[v]=false; pos[i]=0;
  }
  return false;
}
int main(){
  vector<string> rows; string line;
  bool first=true;
  while(getline(cin,line)){
    while(!line.empty()&&(line.back()=='\r'||line.back()==' ')) line.pop_back();
    if(line.empty()) continue;
    rows.push_back(line);
    if(rows.size()==5){
      for(int i=0;i<12;i++){pos[i]=0;fixedv[i]=0;}
      for(int v=1;v<=12;v++) used[v]=false;
      int idx=0; char grid[5][16]; memset(grid,'.',sizeof(grid));
      for(int r=0;r<5;r++){ for(int c=0;c<9&&c<(int)rows[r].size();c++){
        char ch=rows[r][c]; grid[r][c]=ch;
        if(ch=='.') continue;
        if(ch>='A'&&ch<='L'){ int v=ch-'A'+1; fixedv[idx]=v; used[v]=true; }
        idx++;
      }}
      bool f=dfs(0);
      if(!first) printf("\n"); first=false;
      for(int r=0;r<5;r++){
        for(int c=0;c<9;c++){
          char ch=grid[r][c];
          if(ch=='.') putchar('.');
          else {
            // find position index of this cell
            int k=0; for(int rr=0;rr<r;rr++) for(int cc=0;cc<9;cc++) if(grid[rr][cc]!='.') k++;
            for(int cc=0;cc<c;cc++) if(grid[r][cc]!='.') k++;
            putchar('A'+pos[k]-1);
          }
        }
        putchar('\n');
      }
      rows.clear();
    }
  }
  return 0;
}
