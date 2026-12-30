#include <cstdio>
#include <string>
#include <cstring>
using namespace std;
string s; int pos, len;
void skip(){ while(pos<len && s[pos]==' ') pos++; }
bool parse(){
  skip();
  char c = s[pos];
  if(c=='T'){ pos++; return true; }
  if(c=='F'){ pos++; return false; }
  if(s.compare(pos,3,"NOT")==0){ pos+=3; skip(); pos++; /* '(' */ bool v=parse(); skip(); pos++; /* ')' */ return !v; }
  if(s.compare(pos,3,"AND")==0){
    pos+=3; skip(); pos++;
    bool a=parse(); skip(); pos++; /* ',' */
    bool b=parse(); skip(); pos++; /* ')' */
    return a&&b;
  }
  if(s.compare(pos,2,"OR")==0){
    pos+=2; skip(); pos++;
    bool a=parse(); skip(); pos++;
    bool b=parse(); skip(); pos++;
    return a||b;
  }
  pos++; return false;
}
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  char line[4096];
  fgets(line, sizeof line, stdin); // rest of first line
  for(int i=0;i<T;i++){
    if(!fgets(line, sizeof line, stdin)) break;
    s = line; while(!s.empty() && (s[s.size()-1]=='\n'||s[s.size()-1]=='\r')) s.erase(s.size()-1);
    pos=0; len=(int)s.size();
    bool v = parse();
    printf("%c\n", v?'T':'F');
  }
  return 0;
}
