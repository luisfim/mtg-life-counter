#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>

constexpr uint32_t MATCH_SIGNATURE=0x4d545034;
constexpr uint16_t MATCH_VERSION=4;
struct Match {
  uint32_t signature;
  uint16_t version;
  uint8_t players,active,color[4],startSeat;
  int32_t life[4];
  uint16_t commander[4][4][2],poison[4];
  uint32_t turns[4],roundNumber;
  uint64_t gameMs,turnMs,playerMs[4];
};
inline int sourceCount(const Match &s){return s.players==1?4:s.players;}
inline bool validMatch(const Match &s){
  if(s.signature!=MATCH_SIGNATURE||s.version!=MATCH_VERSION||s.players<1||s.players>4||s.active>=s.players||s.startSeat>=s.players||s.roundNumber<1||s.turnMs>s.gameMs)return false;
  for(int p=0;p<4;p++){
    if(s.color[p]>7||s.life[p]<-999||s.life[p]>9999||s.poison[p]>999)return false;
    for(int q=0;q<4;q++)for(int c=0;c<2;c++)if(s.commander[p][q][c]>999)return false;
  }
  return true;
}
inline void newMatch(Match &s,int n,int initial){
  memset(&s,0,sizeof(s));s.signature=MATCH_SIGNATURE;s.version=MATCH_VERSION;
  s.players=n<1?1:n>4?4:n;
  for(int p=0;p<4;p++){s.color[p]=p;s.life[p]=initial<1?1:initial>9999?9999:initial;}
  s.turns[0]=s.roundNumber=1;
}
inline void lifeDelta(Match &s,int p,int delta){
  if(p<0||p>=s.players)return;
  int64_t v=(int64_t)s.life[p]+delta;s.life[p]=v<-999?-999:v>9999?9999:(int32_t)v;
}
inline int poisonTotal(const Match &s,int p){return p<0||p>=s.players?0:s.poison[p];}
inline void poisonDelta(Match &s,int p,int delta){
  if(p<0||p>=s.players)return;
  int v=s.poison[p]+delta;s.poison[p]=v<0?0:v>999?999:v;
}
inline int commanderDelta(Match &s,int p,int source,int c,int delta){
  if(p<0||p>=s.players||source<0||source>=sourceCount(s)||c<0||c>1||(s.players>1&&source==p))return 0;
  int old=s.commander[p][source][c],v=old+delta;v=v<0?0:v>999?999:v;
  s.commander[p][source][c]=v;lifeDelta(s,p,old-v);return v-old;
}
inline bool commanderLimit(const Match &s,int p){
  if(p<0||p>=s.players)return false;
  for(int q=0;q<sourceCount(s);q++)if(s.players==1||q!=p)for(int c=0;c<2;c++)if(s.commander[p][q][c]>=21)return true;
  return false;
}
inline void setStartingPlayer(Match &s,int p){
  if(p<0||p>=s.players)return;
  s.active=p;memset(s.turns,0,sizeof(s.turns));s.turns[p]=1;s.roundNumber=1;
}
inline void setStartingSeat(Match &s,int seat){
  if(seat<0||seat>=s.players)return;
  s.startSeat=seat;setStartingPlayer(s,0);
}
inline void advanceTurn(Match &s){
  s.active=(s.active+1)%s.players;
  uint64_t started=0;for(int p=0;p<s.players;p++)started+=s.turns[p];
  if(started%s.players==0)s.roundNumber++;
  s.turnMs=0;s.turns[s.active]++;
}
inline void advanceClock(Match &s,uint32_t elapsed,bool onMain){
  if(!onMain)return;
  s.gameMs+=elapsed;s.turnMs+=elapsed;s.playerMs[s.active]+=elapsed;
}
struct PlayerArea{int x,y,w,h,cx,cy;};
inline PlayerArea area(int n,int p){
  if(n==1)return {0,0,240,240,120,85};
  if(n==2)return {0,p*120,240,120,120,p?177:63};
  if(n==3&&p==2)return {0,120,240,120,120,177};
  int col=(n==4&&p>=2)?3-p:p%2;
  return {col*120,(p/2)*120,120,120,col?174:66,p/2?177:63};
}
inline int physicalSeat(const Match &s,int p){return (p+s.startSeat)%s.players;}
inline PlayerArea playerArea(const Match &s,int p){return area(s.players,physicalSeat(s,p));}
inline bool inCircle(int x,int y){int dx=x-120,dy=y-120;return dx*dx+dy*dy<=119*119;}
inline int clockX(int){return 120;}
inline int clockY(int n){return n==1?186:120;}
inline bool onClock(int n,int x,int y){if(n==1)return x>=50&&x<190&&y>=164&&y<208;int dx=x-clockX(n),dy=y-clockY(n);return dx*dx+dy*dy<=34*34;}
inline int playerAt(const Match &s,int x,int y){
  if(!inCircle(x,y)||onClock(s.players,x,y))return -1;
  for(int p=0;p<s.players;p++){auto r=playerArea(s,p);if(x>=r.x&&x<r.x+r.w&&y>=r.y&&y<r.y+r.h)return p;}
  return -1;
}
inline int playerRotation(int n,int p){
  if(n==1)return 0;
  if(n==2)return p==1?0:2;
  // Reverse the previous orientation to match the physical table placement.
  return p<2?2:0;
}
inline int playerFacing(const Match &s,int p){return playerRotation(s.players,physicalSeat(s,p));}
// Discrete clockwise quarter-turns around the label centre.
inline void rotatedOffset(int rotation,int x,int y,int &outX,int &outY){
  switch(rotation&3){case 1:outX=-y;outY=x;break;case 2:outX=-x;outY=-y;break;case 3:outX=y;outY=-x;break;default:outX=x;outY=y;}
}
// Main-screen touch regions share boundaries with the rendering.
inline int suggestedLife(int players){return players<=2?20:40;}
constexpr int LIFE_SIDE=42;
inline int mainTarget(const Match &s,int x,int y){
  if(!inCircle(x,y))return -1;
  if(onClock(s.players,x,y))return 1;
  int p=playerAt(s,x,y);if(p<0)return -1;
  if(s.players>2)return 20+p;
  auto r=playerArea(s,p);int dx,dy;
  rotatedOffset((4-playerFacing(s,p))%4,x-r.cx,y-r.cy,dx,dy);
  if(dx < -LIFE_SIDE)return 100+p*2;
  if(dx > LIFE_SIDE)return 101+p*2;
  return 20+p;
}
inline uint32_t matchHash(const uint8_t *p,size_t n){uint32_t h=2166136261u;while(n--){h^=*p++;h*=16777619u;}return h;}
struct SavedMatch{Match match;uint32_t hash;};
inline void sealMatch(SavedMatch &out,const Match &s){memset(&out,0,sizeof(out));out.match=s;out.hash=matchHash((const uint8_t*)&out.match,sizeof(out.match));}
inline bool validSaved(const SavedMatch &s){return validMatch(s.match)&&s.hash==matchHash((const uint8_t*)&s.match,sizeof(s.match));}
