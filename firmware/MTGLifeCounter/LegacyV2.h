#pragma once
#include <stdint.h>
#include <string.h>
#include <stddef.h>

constexpr uint32_t MATCH_SIGNATURE=0x4d545032;
constexpr uint16_t MATCH_VERSION=2;
struct Match {
  uint32_t signature;
  uint16_t version;
  uint8_t players,active;
  uint8_t dead[4],color[4],ended,commanderAutoLife;
  int32_t life[4];
  uint16_t commander[4][4][2],poison[4][4];
  uint32_t turns[4],turnNumber;
  uint64_t gameMs,turnMs,playerMs[4];
};
inline int living(const Match &s){int n=0;for(int p=0;p<s.players;p++)n+=!s.dead[p];return n;}
inline int firstLiving(const Match &s){for(int p=0;p<s.players;p++)if(!s.dead[p])return p;return -1;}
inline int sourceCount(const Match &s){return s.players==1?4:s.players;}
inline bool validMatch(const Match &s){
  if(s.signature!=MATCH_SIGNATURE||s.version!=MATCH_VERSION||s.players<1||s.players>4||s.active>=s.players||s.ended>1||s.commanderAutoLife>1||s.turnNumber<1)return false;
  for(int p=0;p<4;p++){
    if(s.dead[p]>1||s.color[p]>7||s.life[p]<-999||s.life[p]>9999)return false;
    for(int q=0;q<4;q++){
      if(s.poison[p][q]>999)return false;
      for(int c=0;c<2;c++)if(s.commander[p][q][c]>999)return false;
    }
  }
  if(s.turnMs>s.gameMs)return false;
  if(!s.ended&&s.dead[s.active])return false;
  return true;
}
inline void newMatch(Match &s,int n,int initial,bool commanderAutoLife){
  memset(&s,0,sizeof(s));s.signature=MATCH_SIGNATURE;s.version=MATCH_VERSION;
  s.players=n<1?1:n>4?4:n;s.commanderAutoLife=commanderAutoLife;
  for(int p=0;p<4;p++){s.color[p]=p;s.life[p]=initial<1?1:initial>9999?9999:initial;}
  s.turns[0]=s.turnNumber=1;
}
inline void lifeDelta(Match &s,int p,int delta){
  if(p<0||p>=s.players)return;
  int64_t v=(int64_t)s.life[p]+delta;
  s.life[p]=v<-999?-999:v>9999?9999:(int32_t)v;
}
inline int poisonTotal(const Match &s,int p){int n=0;if(p<0||p>=s.players)return 0;for(int q=0;q<4;q++)n+=s.poison[p][q];return n;}
inline void poisonDelta(Match &s,int p,int source,int delta){
  if(p<0||p>=s.players||source<0||source>=sourceCount(s))return;
  int v=s.poison[p][source]+delta;s.poison[p][source]=v<0?0:v>999?999:v;
}
inline int commanderDelta(Match &s,int p,int source,int c,int delta){
  if(p<0||p>=s.players||source<0||source>=sourceCount(s)||c<0||c>1)return 0;
  int old=s.commander[p][source][c],v=old+delta;v=v<0?0:v>999?999:v;
  s.commander[p][source][c]=v;if(s.commanderAutoLife)lifeDelta(s,p,old-v);return v-old;
}
inline void advanceTurn(Match &s){
  if(s.ended||living(s)==0)return;
  for(int step=1;step<=s.players;step++){int p=(s.active+step)%s.players;if(!s.dead[p]){
    s.active=p;s.turnMs=0;s.turns[p]++;s.turnNumber++;return;
  }}
}
// 1 = newly won; 2 = no survivors; 0 = no new ending. Death is always explicit.
inline int markDead(Match &s,int p,bool dead){
  if(p<0||p>=s.players||s.dead[p]==dead)return 0;
  bool wasEnded=s.ended;s.dead[p]=dead;int n=living(s);
  if(n==0){s.ended=1;return wasEnded?0:2;}
  if(dead&&s.players>1&&n==1){s.ended=1;s.active=firstLiving(s);s.turnMs=0;return wasEnded?0:1;}
  if(!dead)s.ended=0;
  if(s.dead[s.active]){s.active=firstLiving(s);s.turnMs=0;s.turns[s.active]++;s.turnNumber++;}
  return 0;
}
inline void advanceClock(Match &s,uint32_t elapsed,bool onMain){
  if(!onMain||s.ended||s.dead[s.active])return;
  s.gameMs+=elapsed;s.turnMs+=elapsed;s.playerMs[s.active]+=elapsed;
}
struct PlayerArea{int x,y,w,h,cx,cy;};
inline PlayerArea area(int n,int p){
  if(n==1)return {0,0,240,240,120,67};
  if(n==2)return {0,p*120,240,120,120,p?177:63};
  if(n==3&&p==2)return {0,120,240,120,120,177};
  return {(p%2)*120,(p/2)*120,120,120,p%2?174:66,p/2?177:63};
}
inline bool inCircle(int x,int y){int dx=x-120,dy=y-120;return dx*dx+dy*dy<=119*119;}
inline bool onClock(int x,int y){int dx=x-120,dy=y-120;return dx*dx+dy*dy<=34*34;}
inline int playerAt(const Match &s,int x,int y){
  if(!inCircle(x,y)||onClock(x,y))return -1;
  for(int p=0;p<s.players;p++){auto r=area(s.players,p);if(x>=r.x&&x<r.x+r.w&&y>=r.y&&y<r.y+r.h)return p;}
  return -1;
}
inline uint32_t matchHash(const uint8_t *p,size_t n){uint32_t h=2166136261u;while(n--){h^=*p++;h*=16777619u;}return h;}
struct SavedMatch{Match match;uint32_t hash;};
inline void sealMatch(SavedMatch &out,const Match &s){memset(&out,0,sizeof(out));out.match=s;out.hash=matchHash((const uint8_t*)&out.match,sizeof(out.match));}
inline bool validSaved(const SavedMatch &s){return validMatch(s.match)&&s.hash==matchHash((const uint8_t*)&s.match,sizeof(s.match));}
