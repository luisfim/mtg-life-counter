#include "../firmware/MTGLifeCounter/MagicCore.h"
#include "../firmware/MTGLifeCounter/Migration.h"
#include <assert.h>
#include <stdio.h>
int main(){
  Match s;
  for(int n=1;n<=4;n++){
    newMatch(s,n,40);assert(validMatch(s));
    for(int step=0;step<n*3;step++){
      assert(s.active==step%n);assert(s.roundNumber==(uint32_t)(step/n+1));
      advanceClock(s,1000,true);advanceTurn(s);assert(s.turnMs==0);
    }
    assert(s.roundNumber==4&&s.gameMs==(uint64_t)n*3000);
    uint64_t t=s.gameMs;advanceClock(s,5000,false);assert(s.gameMs==t);
    lifeDelta(s,0,-50);assert(s.life[0]==-10);
    advanceClock(s,1000,true);assert(s.gameMs==t+1000); // negative life never disables clocks
    lifeDelta(s,0,-100000);assert(s.life[0]==-999);lifeDelta(s,0,100000);assert(s.life[0]==9999);
    for(int p=0;p<n;p++){auto r=area(n,p);assert(playerAt(s,r.cx,r.cy)==p);}
    assert(playerAt(s,clockX(n),clockY(n))==-1);assert(playerAt(s,0,0)==-1);
    SavedMatch saved;sealMatch(saved,s);assert(validSaved(saved));saved.match.life[0]--;assert(!validSaved(saved));
  }
  for(int n=2;n<=4;n++)for(int first=0;first<n;first++){
    newMatch(s,n,40);setStartingPlayer(s,first);
    for(int step=0;step<n*3;step++){
      assert(s.active==(first+step)%n);assert(s.roundNumber==(uint32_t)(step/n+1));
      advanceClock(s,250,false);assert(s.gameMs==0);advanceTurn(s);
    }
    assert(s.roundNumber==4);SavedMatch saved;sealMatch(saved,s);assert(validSaved(saved));
  }
  // In screen coordinates (y points down), positive cross product is clockwise.
  for(int n=3;n<=4;n++)for(int first=0;first<n;first++){
    newMatch(s,n,40);setStartingPlayer(s,first);
    for(int step=0;step<n*2;step++){
      auto from=area(n,s.active);advanceTurn(s);auto to=area(n,s.active);
      int cross=(from.cx-120)*(to.cy-120)-(from.cy-120)*(to.cx-120);
      assert(cross>0);
      assert(mainTarget(s,to.cx,to.cy)==20+s.active);
    }
  }
  assert(area(4,0).x==0&&area(4,0).y==0);
  assert(area(4,1).x==120&&area(4,1).y==0);
  assert(area(4,2).x==120&&area(4,2).y==120);
  assert(area(4,3).x==0&&area(4,3).y==120);
  assert(onClock(1,51,165)&&onClock(1,189,207)&&!onClock(1,195,186));
  newMatch(s,4,40);
  commanderDelta(s,0,1,0,11);commanderDelta(s,0,2,0,10);
  assert(s.life[0]==19&&!commanderLimit(s,0)); // distinct commanders never combine for 21
  commanderDelta(s,0,1,1,10);assert(s.life[0]==9&&!commanderLimit(s,0)); // partners also distinct
  commanderDelta(s,0,1,0,10);assert(s.life[0]==-1&&commanderLimit(s,0));
  commanderDelta(s,0,1,0,-50);assert(s.life[0]==20&&s.commander[0][1][0]==0&&!commanderLimit(s,0));
  assert(commanderDelta(s,0,0,0,1)==0&&commanderDelta(s,0,4,0,1)==0);
  poisonDelta(s,0,4);poisonDelta(s,0,6);assert(poisonTotal(s,0)==10&&s.life[0]==20);
  advanceTurn(s);assert(s.active==1&&s.roundNumber==1); // no automatic elimination
  poisonDelta(s,0,-99);assert(poisonTotal(s,0)==0);
  newMatch(s,1,20);commanderDelta(s,0,3,1,4);assert(s.life[0]==16);advanceTurn(s);assert(s.roundNumber==2);
  assert(playerRotation(2,0)==2&&playerRotation(2,1)==0);
  for(int n=3;n<=4;n++)for(int p=0;p<n;p++)assert(playerRotation(n,p)==(p<2?2:0));
  for(int rot=0;rot<4;rot++){
    int x,y,bx,by;rotatedOffset(rot,12,-9,x,y);rotatedOffset((4-rot)%4,x,y,bx,by);assert(bx==12&&by==-9);
  }
  assert(suggestedLife(1)==20&&suggestedLife(2)==20&&suggestedLife(3)==40&&suggestedLife(4)==40);
  for(int n=1;n<=4;n++){
    newMatch(s,n,20);
    assert(mainTarget(s,0,0)==-1&&mainTarget(s,120,clockY(n))==1);
    for(int p=0;p<n;p++){
      auto r=area(n,p);assert(mainTarget(s,r.cx,r.cy)==20+p);
      if(n<=2){
        for(int d=-70;d<=70;d++){
          int dx,dy;rotatedOffset(playerRotation(n,p),d,0,dx,dy);
          int id=d<-LIFE_SIDE?100+p*2:d>LIFE_SIDE?101+p*2:20+p;
          assert(mainTarget(s,r.cx+dx,r.cy+dy)==id);
        }
        // A touch well above/below the glyph still adjusts the same side.
        int dx,dy;rotatedOffset(playerRotation(n,p),65,22,dx,dy);
        assert(mainTarget(s,r.cx+dx,r.cy+dy)==101+p*2);
      }
    }
    // Every visible pixel maps to exactly one action, never an inactive player.
    for(int y=0;y<240;y++)for(int x=0;x<240;x++){
      int id=mainTarget(s,x,y);
      if(!inCircle(x,y)){assert(id==-1);continue;}
      assert(id==1||(id>=20&&id<20+n)||(n<=2&&id>=100&&id<100+n*2));
      if(onClock(n,x,y))assert(id==1);
    }
  }
  // Random physical seat is J1; following labels/turns are always clockwise.
  for(int n=2;n<=4;n++)for(int seat=0;seat<n;seat++){
    newMatch(s,n,20);setStartingSeat(s,seat);
    assert(s.active==0&&s.turns[0]==1&&s.startSeat==seat);
    for(int turn=0;turn<n*2;turn++){
      int p=s.active;auto r=playerArea(s,p);
      assert(physicalSeat(s,p)==(p+seat)%n);
      assert(mainTarget(s,r.cx,r.cy)==20+p);
      assert(playerFacing(s,p)==playerRotation(n,(p+seat)%n));
      SavedMatch saved;sealMatch(saved,s);assert(validSaved(saved));
      Match resumed=saved.match;assert(resumed.startSeat==seat&&resumed.active==p);
      advanceTurn(s);auto next=playerArea(s,s.active);
      assert(s.active==(p+1)%n&&s.roundNumber==(uint32_t)((turn+1)/n+1));
      if(n>=3)assert((r.cx-120)*(next.cy-120)-(r.cy-120)*(next.cx-120)>0);
    }
  }
  LegacyV3::Match v3;LegacyV3::newMatch(v3,4,40);LegacyV3::advanceTurn(v3);
  v3.life[2]=-7;v3.poison[3]=9;v3.commander[0][2][1]=5;v3.gameMs=1000;v3.turnMs=500;
  LegacyV3::SavedMatch v3saved;LegacyV3::sealMatch(v3saved,v3);
  assert(migrateV3(v3saved,s)&&validMatch(s));
  assert(s.startSeat==0&&s.active==1&&s.life[2]==-7&&s.poison[3]==9&&s.commander[0][2][1]==5);
  assert(s.gameMs==1000&&s.turnMs==500&&s.turns[1]==1);
  v3saved.match.life[0]--;assert(!migrateV3(v3saved,s));
  LegacyV2::Match old;LegacyV2::newMatch(old,2,40,false);LegacyV2::advanceTurn(old);
  old.poison[0][0]=4;old.poison[0][1]=6;old.commander[0][1][0]=7;old.life[0]=-5;old.gameMs=1500;old.turnMs=500;
  LegacyV2::SavedMatch snapshot;LegacyV2::sealMatch(snapshot,old);
  assert(migrateV2(snapshot,s)&&validMatch(s));
  assert(s.players==2&&s.active==1&&s.roundNumber==1&&s.life[0]==-5&&s.poison[0]==10&&s.commander[0][1][0]==7);
  commanderDelta(s,0,1,0,1);assert(s.life[0]==-6);advanceTurn(s);assert(s.roundNumber==2);
  snapshot.match.life[0]--;assert(!migrateV2(snapshot,s));
  puts("PASS: full rounds 1-4, negative life, pause, commander life deduction/per-source/per-partner 21, global poison, no elimination, save CRC, solo hit regions, rotations, V2 migration");
}
