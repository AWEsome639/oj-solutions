#include <cstdio>
#include <string>
#include <vector>
using namespace std;
int main(){
  vector<string> tk; char buf[8];
  while(scanf("%7s", buf)==1){ tk.push_back(string(buf)); }
  int cases = (int)tk.size()/64;
  for(int cs=0; cs<cases; cs++){
    char b[8][8]; int rk=-1, ck=-1;
    for(int i=0;i<8;i++) for(int j=0;j<8;j++){
      string s = tk[cs*64 + i*8 + j];
      b[i][j] = s[0]=='-' ? '-' : (s=="BK"?'K': (s[1]=='K'?'k': (s[1]=='H'?'h': (s[1]=='P'?'p': '?'))));
      // encode: black K 'K', white pieces: WK->'k', WH->'h', WP->'p'
      if(s=="BK"){ rk=i; ck=j; }
    }
    bool check=false;
    for(int i=0;i<8 && !check;i++) for(int j=0;j<8 && !check;j++){
      char p = b[i][j];
      if(p=='h'){ int dr=rk-i, dc=ck-j; if(dr*dr+dc*dc==5) check=true; }
      else if(p=='k'){ if(rk>=i-1&&rk<=i+1&&ck>=j-1&&ck<=j+1) check=true; }
      else if(p=='p'){ if(rk==i-1 && (ck==j-1||ck==j+1)) check=true; }
    }
    printf("Case #%d: %s\n", cs+1, check?"Check":"Not Check");
  }
  return 0;
}
