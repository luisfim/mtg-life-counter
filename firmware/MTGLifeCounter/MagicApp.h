#pragma once
#include "Hardware.h"
#include "MagicCore.h"
#include "Migration.h"
#include <Preferences.h>
#include "Battery.h"

enum class View{Home,ConfirmNew,Players,InitialLife,Roulette,Main,Player,Colors,Sources,Counter,Dice,Settings,Stats,CounterMenu,PairCounter,GenericCounter};
View view=View::Home,history[12];int historyN=0;
Match match={};Preferences store;
bool hasMatch=false,nvsOK=false,saveOK=true,needsSave=false,redraw=true;
bool autoDim=true,dimmed=false;
uint8_t brightness=65; // Maps to the previous 70% physical backlight duty.
void applyBrightness(){backlight(brightnessToHardware(brightness,dimmed));}
uint16_t colorPalette[]={0xf800,0x07e0,0x2104,0xffff,0x001f,0x8410};
int powerCount=1,toughCount=1,genericCount=0;
bool dieAnimating=false;uint32_t dieAt=0,animFrameAt=0;String dieFinal;
void randomizeColors(){uint8_t c[]={0,1,2,3,4,5};for(int i=5;i>0;i--){int j=rng(i+1);uint8_t t=c[i];c[i]=c[j];c[j]=t;}for(int p=0;p<4;p++)match.color[p]=c[p];}
int draftPlayers=2,draftLife=20,selected=0,source=0,commanderId=0,statsPlayer=0;
bool poisonMode=false;
int rouletteSeat=0,rouletteStep=0,rouletteSteps=0;
uint32_t rouletteNext=0;
int die=0;String dieResult="--";
uint64_t paintedGameSecond=0,paintedTurnSecond=0;
uint32_t lastTick=0,lastPaint=0,lastInteraction=0,lastSave=0,lastPoll=0,lastGood=0;
bool finger=false,buttonRaw=false,buttonStable=false,gestureMutated=false;
uint32_t heldAt=0,lastRepeat=0,buttonChanged=0,buttonAt=0;
int tx=0,ty=0,startX=0,startY=0,pressed=-1,heldLifeDelta=0;
struct Target{int id,x,y,w,h;};Target targets[24];int targetN=0;
bool inside(int x,int y,const Target &b){return x>=b.x&&x<b.x+b.w&&y>=b.y&&y<b.y+b.h;}
bool pressedInside(int id,int x,int y,int w,int h){return finger&&pressed==id&&tx>=x&&tx<x+w&&ty>=y&&ty<y+h;}
void ui(int id,int x,int y,int w,int h,const String &s,uint16_t c=0x2945,int size=2){
  if(targetN<24)targets[targetN++]={id,x,y,w,h};
  bool active=pressedInside(id,x,y,w,h);
  fb.fillRoundRect(x,y,w,h,5,active?0x6b6d:c);fb.drawRoundRect(x,y,w,h,5,active?PAPER:shade(c,60));
  label(x+w/2,y+h/2,s,size);
}
void pageTitle(const String &s){label(120,33,s,s.length()>15?1:2);}
GFXcanvas16 textTile(128,48);
void rotatedLabel(int cx,int cy,const String &s,int size,uint16_t color,int rotation){
  if(!rotation){label(cx,cy,s,size,color);return;}
  if(!textTile.getBuffer())return;
  textTile.fillScreen(0x0001);textTile.setTextColor(color);textTile.setTextSize(size);textTile.setTextWrap(false);
  int16_t bx,by;uint16_t w,h;textTile.getTextBounds(s,0,0,&bx,&by,&w,&h);
  textTile.setCursor(64-w/2-bx,24-h/2-by);textTile.print(s);
  for(int y=0;y<48;y++)for(int x=0;x<128;x++){
    uint16_t pixel=textTile.getBuffer()[y*128+x];if(pixel==0x0001)continue;
    int dx,dy;rotatedOffset(rotation,x-64,y-24,dx,dy);fb.drawPixel(cx+dx,cy+dy,pixel);
  }
}
void circularMask(){
  uint16_t *pixels=fb.getBuffer();
  for(int y=0;y<240;y++)for(int x=0;x<240;x++)if(!inCircle(x,y))pixels[y*240+x]=INK;
}
void backUi(){}
String elapsedText(uint64_t ms){
  uint64_t seconds=ms/1000;char b[24];
  if(seconds>=3600)snprintf(b,sizeof(b),"%llu:%02u:%02u",(unsigned long long)(seconds/3600),(unsigned)(seconds/60%60),(unsigned)(seconds%60));
  else snprintf(b,sizeof(b),"%02u:%02u",(unsigned)(seconds/60),(unsigned)(seconds%60));return String(b);
}
void recordChange(){needsSave=true;redraw=true;gestureMutated=true;}
void clockTick(){
  uint32_t now=millis();advanceClock(match,now-lastTick,hasMatch&&view==View::Main);lastTick=now;
}
bool saveMatch(){
  if(!hasMatch||!nvsOK){saveOK=false;return false;}
  clockTick();SavedMatch snapshot;sealMatch(snapshot,match);
  saveOK=store.putBytes("match-v4",&snapshot,sizeof(snapshot))==sizeof(snapshot);
  if(saveOK)needsSave=false;else Serial.println("ERROR: could not save match");
  lastSave=millis();redraw=true;return saveOK;
}
void saveConfig(){
  if(!nvsOK)return;
  store.putUChar("light-ui",brightness);store.putUChar("light",brightnessToHardware(brightness));store.putBool("dim",autoDim);
}
void activity(){lastInteraction=millis();if(dimmed){dimmed=false;applyBrightness();}redraw=true;}
void go(View v,bool push=true){
  clockTick();if(view==View::Main)saveMatch();
  if(view==View::PairCounter){powerCount=toughCount=1;}
  if(view==View::GenericCounter)genericCount=0;
  dieAnimating=false;
  if(push&&historyN<12)history[historyN++]=view;
  view=v;pressed=-1;redraw=true;
}
void showMain(){clockTick();historyN=0;view=View::Main;pressed=-1;redraw=true;}
void back(){
  if(view==View::Roulette)return;
  if(view==View::Home)return;
  if(view==View::Main){go(View::Home);return;}
  if(view==View::PairCounter)powerCount=toughCount=1;
  if(view==View::GenericCounter)genericCount=0;
  dieAnimating=false;
  if(historyN){clockTick();view=history[--historyN];pressed=-1;redraw=true;}
  else go(View::Home,false);
  if(needsSave)saveMatch();
}
void observeLife(int before,int after){
  int applied=after-before;if(!applied)return;
  heldLifeDelta+=applied;recordChange();
}
void directLife(int p,int delta){
  int before=match.life[p];lifeDelta(match,p,delta);observeLife(before,match.life[p]);
}
bool repeatable(int id){return (id>=700&&id<=705)||(id>=100&&id<108)||id==30||id==31||id==42||id==43||id==52||id==53;}
bool repeatLife(int id){return (id>=700&&id<=705)||(id>=100&&id<108)||id==30||id==31||id==42||id==43;}
int targetAt(int x,int y){
  if(y<25)return -1;
  if(view==View::PairCounter){int dx=x-120,dy=y-120;if(abs(dx)<12&&abs(dy)<12)return -1;return abs(dy)>=abs(dx)?(dy<0?700:701):(dx<0?702:703);}
  if(view==View::GenericCounter)return y<120?704:705;
  if(view==View::Main)return mainTarget(match,x,y);
  for(int i=0;i<targetN;i++)if(inside(x,y,targets[i]))return targets[i].id;
  return -1;
}
void drawMain(int highlight=-1){
  for(int p=0;p<match.players;p++){
    auto r=playerArea(match,p);uint16_t c=colorPalette[match.color[p]];bool active=p==(highlight<0?match.active:highlight);
    fb.fillRect(r.x,r.y,r.w,r.h,shade(c,active?48:22));
    if(match.players<=2){
      // Broad side regions, with a central strip reserved for player details.
      fb.fillRect(0,r.y,120-LIFE_SIDE,r.h,shade(c,active?43:19));
      fb.fillRect(121+LIFE_SIDE,r.y,240-(121+LIFE_SIDE),r.h,shade(c,active?43:19));
      if(finger&&(pressed==100+p*2||pressed==101+p*2)){
        bool localPlus=pressed==101+p*2;
        bool right=(playerFacing(match,p)==2)?!localPlus:localPlus;
        int x=right?121+LIFE_SIDE:0,w=right?240-(121+LIFE_SIDE):120-LIFE_SIDE;
        fb.fillRect(x,r.y,w,r.h,shade(c,70));
      }
    }
    if(finger&&pressed==20+p){
      if(match.players<=2)fb.fillRect(120-LIFE_SIDE,r.y,LIFE_SIDE*2+1,r.h,shade(c,65));
      else fb.fillRect(r.x,r.y,r.w,r.h,shade(c,65));
    }
    if(active&&match.players>1){int radius=36;
      fb.drawCircle(r.cx,r.cy,radius+3,shade(c,28));fb.drawCircle(r.cx,r.cy,radius+1,shade(c,50));fb.drawCircle(r.cx,r.cy,radius,shade(c,90));
    }
    int rotation=playerFacing(match,p),dx,dy;
    rotatedOffset(rotation,0,match.players==1?-39:-26,dx,dy);
    rotatedLabel(r.cx+dx,r.cy+dy,"P"+String(p+1),1,PAPER,rotation);
    String life=String(match.life[p]);int size=match.players<=2?4:3;
    if(match.players==1)size=6;else if(match.players==3&&r.w>200)size=4;
    int available=match.players==1?84:match.players==2?80:r.w<200?92:126;
    while(size>2&&life.length()*6*size>available)size--;
    rotatedLabel(r.cx,r.cy,life,size,PAPER,rotation);
    if(match.players<=2){
      for(int op=0;op<2;op++){
        int distance=match.players==1?75:65;
        rotatedOffset(rotation,op?distance:-distance,0,dx,dy);
        rotatedLabel(r.cx+dx,r.cy+dy,op?"+":"-",2,PAPER,rotation);
      }
    }
  }
  int cx=clockX(match.players),cy=clockY(match.players);
  bool heldClock=finger&&pressed==1&&onClock(match.players,tx,ty);
  if(match.players==1){
    fb.fillRoundRect(50,164,140,44,12,heldClock?0x4208:INK);
    label(120,177,"GAME "+elapsedText(match.gameMs),1);
    label(120,195,"R"+String(match.roundNumber)+"  "+elapsedText(match.turnMs),1);
    if(!saveOK)fb.fillRect(118,202,4,3,0xf800);
    return;
  }
  fb.fillCircle(cx,cy,34,heldClock?0x4208:INK);fb.drawCircle(cx,cy,34,PAPER);
  label(cx,cy-20,"GAME",1);label(cx,cy-8,elapsedText(match.gameMs),1);
  label(cx,cy+6,"R"+String(match.roundNumber),1);label(cx,cy+19,elapsedText(match.turnMs),1);
  if(!saveOK)fb.fillRect(cx-2,cy+29,4,3,0xf800);
}
void draw(){
  fb.fillScreen(INK);targetN=0;
  switch(view){
  case View::Home:
    pageTitle("MTG LIFE COUNTER");ui(10,43,54,154,27,"CONTINUE",hasMatch?0x03cc:0x1082,1);
    ui(11,43,87,154,27,"NEW GAME",0x2945,1);ui(730,43,120,154,27,"COUNTER",0x2945,1);
    ui(12,43,157,73,28,"DICE",0x2945,1);ui(13,124,157,73,28,"SETTINGS",0x2945,1);break;
  case View::CounterMenu:
    pageTitle("COUNTERS");ui(731,43,70,154,46,"+1/+1",0x2945,2);ui(732,43,135,154,46,"COUNTER",0x2945,1);break;
  case View::PairCounter:{
    String value=(powerCount>=0?String("+"):String(""))+String(powerCount)+"/"+(toughCount>=0?String("+"):String(""))+String(toughCount);
    int size=7;while(size>1&&value.length()*6*size>215)size--;label(120,120,value,size);break;}
  case View::GenericCounter:{
    String value=String(genericCount);int size=16;while(size>1&&value.length()*6*size>200)size--;
    // Default GFX digit ink occupies rows 0..6 and columns 0..4 (advance 6).
    fb.setTextColor(PAPER);fb.setTextSize(size);fb.setTextWrap(false);
    fb.setCursor(120-((int)value.length()*6-1)*size/2,120-7*size/2);fb.print(value);break;}
  case View::ConfirmNew:
    pageTitle("NEW GAME?");label(120,71,"Replaces your saved",1);label(120,89,"game when you start",1);
    ui(14,53,116,134,35,"YES",0x03cc);ui(0,53,165,134,31,"CANCEL",0x2945,1);break;
  case View::Players:
    pageTitle("PLAYERS");label(120,81,String(draftPlayers),5);
    ui(15,44,119,62,36,"-");ui(16,134,119,62,36,"+");ui(17,60,169,120,30,"NEXT",0x03cc,1);backUi();break;
  case View::InitialLife:
    pageTitle("STARTING LIFE");label(120,74,String(draftLife),4);
    ui(30,39,103,68,31,"-");ui(31,133,103,68,31,"+");
    ui(32,33,144,52,25,"20",0x2945,1);ui(33,94,144,52,25,"30",0x2945,1);ui(34,155,144,52,25,"40",0x2945,1);
    ui(35,66,179,108,27,"START",0x03cc,1);backUi();break;
  case View::Roulette:
    drawMain(rouletteSeat);targetN=0;
    fb.fillCircle(120,120,34,INK);fb.drawCircle(120,120,34,PAPER);
    label(120,107,rouletteStep==rouletteSteps?"STARTS":"DRAW",1);
    label(120,131,"P"+String(rouletteSeat+1),2);break;
  case View::Main:drawMain();break;
  case View::Player:
    fb.fillScreen(shade(colorPalette[match.color[selected]],12));
    targets[targetN++]={46,45,28,150,35};label(120,43,"PLAYER "+String(selected+1),2);
    ui(42,-1,76,71,69,"-",0x2945,3);ui(43,170,76,71,69,"+",0x2945,3);
    {String v=String(match.life[selected]);int z=5;while(z>1&&v.length()*6*z>88)z--;label(120,110,v,z);}
    ui(40,30,158,180,30,"COMMANDER",commanderLimit(match,selected)?0x9000:0x2945,1);
    ui(41,47,195,146,26,"POISON: "+String(poisonTotal(match,selected)),poisonTotal(match,selected)>=10?0x9000:0x2945,1);break;
  case View::Colors:{
    pageTitle("COLOR P"+String(selected+1));const char* names[]={"BLUE","GREEN","BLACK","WHITE","RED","COLORLESS"};
    for(int i=0;i<6;i++){int x=i%2?125:30,y=59+(i/2)*46;ui(60+i,x,y,85,38,"",colorPalette[i],1);label(x+42,y+19,names[i],1,i==3?INK:PAPER);}break;}
  case View::Sources:{
    pageTitle("COMMANDER DAMAGE");int row=0;
    for(int q=0;q<sourceCount(match);q++){
      if(match.players>1&&q==selected)continue;
      String name=match.players==1?"SOURCE "+String(q+1):"PLAYER "+String(q+1);
      name+=": "+String(match.commander[selected][q][0]);
      if(match.commander[selected][q][1])name+="/"+String(match.commander[selected][q][1]);
      bool limit=match.commander[selected][q][0]>=21||match.commander[selected][q][1]>=21;
      ui(80+q,43,53+row++*35,154,29,name,limit?0x9000:0x2945,1);
    }
    backUi();break;}
  case View::Counter:{
    pageTitle(poisonMode?"POISON P"+String(selected+1):String("CMD ")+(match.players==1?"S":"P")+String(source+1));
    int count=poisonMode?match.poison[selected]:match.commander[selected][source][commanderId];
    label(120,75,String(count),4,count>=(poisonMode?10:21)?0xf980:PAPER);
    if(poisonMode)label(120,108,count>=10?"10+ POISON":"LIMIT: 10",1);
    else ui(51,70,98,100,26,"COMMANDER "+String(commanderId?'B':'A'),0x2945,1);
    ui(52,40,136,65,38,"-");ui(53,135,136,65,38,"+");
    if(!poisonMode)label(120,189,count>=21?"21+ FROM THIS COMMANDER":"Damage also reduces life",1);
    backUi();break;}
  case View::Dice:{
    pageTitle("DICE");const char* names[]={"COIN","D6","D20","PLANAR"};
    for(int i=0;i<4;i++)ui(90+i,(i%2)?126:35,(i/2)?91:51,79,30,names[i],die==i?0x03cc:0x2945,1);
    label(120,156,dieResult,dieResult.length()>8?1:3);backUi();break;}
  case View::Settings:
    pageTitle("SETTINGS");label(120,80,"Brightness: "+String(brightness)+"%",1);
    ui(113,47,104,55,35,"-");ui(114,138,104,55,35,"+");
    ui(115,43,165,154,28,autoDim?"DIM 60s: ON":"DIM 60s: OFF",0x2945,1);break;
  case View::Stats:
    pageTitle("TIMES / TURNS");label(120,55,"Game "+elapsedText(match.gameMs),1);label(120,76,"Round "+String(match.roundNumber),1);
    label(120,111,"P"+String(statsPlayer+1),2);
    label(120,138,"Time: "+elapsedText(match.playerMs[statsPlayer]),1);label(120,159,"Turns started: "+String(match.turns[statsPlayer]),1);
    ui(121,44,178,56,25,"<",0x2945,1);ui(122,140,178,56,25,">",0x2945,1);backUi();break;
  }
  drawBattery();circularMask();present();
  paintedGameSecond=match.gameMs/1000;paintedTurnSecond=match.turnMs/1000;
  redraw=false;lastPaint=millis();
}
String dieValue(){
 if(die==0)return rng(2)?"HEADS":"TAILS";
 if(die==1)return String(rng(6)+1);if(die==2)return String(rng(20)+1);
 int n=rng(6);return n<4?"EMPTY":n==4?"CHAOS":"PLANESWALK";
}
void roll(){
 if(dieAnimating)return;dieFinal=dieValue();dieResult="...";dieAnimating=true;dieAt=millis();animFrameAt=0;
 redraw=true;
}
void animationTick(uint32_t now){
 if(dieAnimating&&view==View::Dice){if(now-dieAt>=560){dieAnimating=false;dieResult=dieFinal;redraw=true;}else if(now-animFrameAt>=65){animFrameAt=now;dieResult=dieValue();redraw=true;}}
}
void action(int id,int step=1){
  activity();
  if(id==0){back();return;}
  if(view==View::Main){
    if(id==1){advanceTurn(match);recordChange();saveMatch();return;}
    if(id>=100&&id<108){int p=(id-100)/2;directLife(p,(id%2?1:-1)*step);return;}
    if(id>=20&&id<24){selected=id-20;go(View::Player);return;}
  }
  switch(view){
  case View::CounterMenu:
    if(id==731){powerCount=toughCount=1;go(View::PairCounter);}if(id==732){genericCount=0;go(View::GenericCounter);}break;
  case View::PairCounter:
    if(id==700){powerCount+=step;toughCount+=step;}if(id==701){powerCount-=step;toughCount-=step;}
    if(id==702)powerCount+=step;if(id==703)toughCount+=step;
    powerCount=constrain(powerCount,-9999,9999);toughCount=constrain(toughCount,-9999,9999);break;
  case View::GenericCounter:
    if(id==704)genericCount+=step;if(id==705)genericCount-=step;genericCount=constrain(genericCount,-999999,999999);break;
  case View::Home:
    if(id==10&&hasMatch)showMain();
    if(id==11){draftPlayers=2;draftLife=20;go(hasMatch?View::ConfirmNew:View::Players);}
    if(id==730)go(View::CounterMenu);if(id==12){dieResult="--";go(View::Dice);}if(id==13)go(View::Settings);break;
  case View::ConfirmNew:if(id==14)go(View::Players);break;
  case View::Players:
    if(id==15)draftPlayers=max(1,draftPlayers-1);if(id==16)draftPlayers=min(4,draftPlayers+1);if(id==17){draftLife=suggestedLife(draftPlayers);go(View::InitialLife);}break;
  case View::InitialLife:
    if(id==30)draftLife=max(1,draftLife-step);if(id==31)draftLife=min(9999,draftLife+step);
    if(id==32)draftLife=20;if(id==33)draftLife=30;if(id==34)draftLife=40;
    if(id==35){
      newMatch(match,draftPlayers,draftLife);randomizeColors();hasMatch=true;
      if(match.players==1){saveMatch();showMain();}
      else{
        setStartingSeat(match,rng(match.players));saveMatch();
        rouletteStep=0;rouletteSeat=(match.players-match.startSeat)%match.players;rouletteSteps=match.players*3+match.startSeat;
        rouletteNext=millis()+70;go(View::Roulette,false);historyN=0;
      }
    }break;
  case View::Player:
    if(id==40){poisonMode=false;go(View::Sources);}if(id==41){poisonMode=true;go(View::Counter);}
    if(id==42)directLife(selected,-step);if(id==43)directLife(selected,step);if(id==46)go(View::Colors);break;
  case View::Colors:if(id>=60&&id<66){match.color[selected]=id-60;recordChange();}break;
  case View::Sources:if(id>=80&&id<84){source=id-80;commanderId=0;go(View::Counter);}break;
  case View::Counter:
    if(id==51)commanderId=1-commanderId;
    if(id==52||id==53){int delta=id==52?-1:1;
      if(poisonMode)poisonDelta(match,selected,delta);
      else{int before=match.life[selected];commanderDelta(match,selected,source,commanderId,delta);observeLife(before,match.life[selected]);}
      recordChange();}
    break;
  case View::Dice:if(id>=90&&id<94&&!dieAnimating){die=id-90;roll();}break;
  case View::Settings:
    if(id==113)brightness=max(0,(int)brightness-10);if(id==114)brightness=min(100,(int)brightness+10);
    if(id==115)autoDim=!autoDim;
    saveConfig();applyBrightness();break;
  case View::Stats:
    if(id==121)statsPlayer=(statsPlayer+match.players-1)%match.players;if(id==122)statsPlayer=(statsPlayer+1)%match.players;break;
  default:break;
  }
  redraw=true;
}
void pollTouch(uint32_t now){
  if(now-lastPoll<16)return;lastPoll=now;if(!finger&&!touchIRQ)return;touchIRQ=false;
  int x,y;bool down;
  if(!touchRead(x,y,down)){
    if(finger&&now-lastGood>300){finger=false;pressed=-1;redraw=true;if(needsSave)saveMatch();}
    return;
  }
  lastGood=now;
  if(down){
    bool moved=x!=tx||y!=ty;tx=x;ty=y;
    if(!finger){finger=true;heldAt=lastRepeat=now;startX=x;startY=y;pressed=targetAt(x,y);gestureMutated=false;heldLifeDelta=0;activity();
      if(repeatable(pressed))action(pressed);
    }else{lastInteraction=now;if(moved)redraw=true;}
    if(finger&&repeatable(pressed)&&targetAt(tx,ty)==pressed&&now-heldAt>=500&&now-lastRepeat>=180){
      lastRepeat=now;action(pressed,repeatLife(pressed)&&now-heldAt>=1800?10:1);
      if(needsSave&&now-lastSave>=2000)saveMatch();
    }
  }else if(finger){
    finger=false;int id=pressed;pressed=-1;redraw=true;
    bool same=targetAt(tx,ty)==id&&abs(tx-startX)<22&&abs(ty-startY)<22;
    if(same&&id>=0&&!repeatable(id)){
      if(view==View::Main&&id==1&&now-heldAt>=750){statsPlayer=match.active;go(View::Stats);}
      else action(id);
    }
    if(needsSave)saveMatch();
  }
}
void confirmPhysical(){
  if(view==View::Roulette)return;
  if(view==View::Home)action(hasMatch?10:11);
  else if(view==View::ConfirmNew)action(14);
  else if(view==View::Players)action(17);
  else if(view==View::InitialLife)action(35);
  else if(view==View::Dice)roll();
  else back();
}
void pollPhysical(uint32_t now){
  bool raw=digitalRead(USER_BUTTON)==LOW;
  if(raw!=buttonRaw){buttonRaw=raw;buttonChanged=now;}
  if(raw==buttonStable||now-buttonChanged<35)return;
  buttonStable=raw;activity();
  if(raw){buttonAt=now;return;}
  if(finger){finger=false;pressed=-1;if(needsSave)saveMatch();}
  if(now-buttonAt>=750)confirmPhysical();else back();
}
void magicBegin(){
  hardwareBegin();nvsOK=store.begin("magic-v2",false);saveOK=nvsOK;
  if(nvsOK){
    brightness=store.getBytesLength("light-ui")==1
      ?constrain(store.getUChar("light-ui",65),0,100)
      :brightnessFromHardware(constrain(store.getUChar("light",70),30,100));
    autoDim=store.getBool("dim",true);
    if(store.getBytesLength("match-v4")==sizeof(SavedMatch)){
      SavedMatch data;if(store.getBytes("match-v4",&data,sizeof(data))==sizeof(data)&&validSaved(data)){match=data.match;hasMatch=true;}
    }else if(store.getBytesLength("match-v3")==sizeof(LegacyV3::SavedMatch)){
      LegacyV3::SavedMatch old;
      if(store.getBytes("match-v3",&old,sizeof(old))==sizeof(old)&&migrateV3(old,match)){
        hasMatch=true;saveMatch();Serial.println("V3 match imported; player identities retained.");
      }
    }else if(store.getBytesLength("match")==sizeof(LegacyV2::SavedMatch)){
      LegacyV2::SavedMatch old;
      if(store.getBytes("match",&old,sizeof(old))==sizeof(old)&&migrateV2(old,match)){
        hasMatch=true;saveMatch();Serial.println("V2 match imported into V3; legacy save retained.");
      }
    }
  }
  if(hasMatch){for(int p=0;p<4;p++)match.color[p]%=6;}
  batteryBegin();
  view=View::Home;historyN=0;finger=false;pressed=-1;
  applyBrightness();lastTick=lastInteraction=lastSave=millis();draw();
  Serial.println("MTG Life Counter ready. Short BOOT: back. Long BOOT: contextual confirmation.");
}
void magicLoop(){
  clockTick();uint32_t now=millis();pollTouch(now);pollPhysical(now);now=millis();
  if(view==View::Roulette&&(int32_t)(now-rouletteNext)>=0){
    if(rouletteStep<rouletteSteps){
      rouletteStep++;rouletteSeat=(rouletteStep+match.players-match.startSeat)%match.players;
      rouletteNext=now+(rouletteStep==rouletteSteps?800:70+rouletteStep*rouletteStep*2);
      redraw=true;
    }else{showMain();lastTick=millis();}
  }
  animationTick(now);int oldBattery=batteryPercent;batteryTick();if(oldBattery!=batteryPercent)redraw=true;
  if(autoDim&&!dimmed&&now-lastInteraction>=60000){dimmed=true;applyBrightness();}
  if(!autoDim&&dimmed){dimmed=false;applyBrightness();}
  if(hasMatch&&view==View::Main&&!finger&&now-lastSave>=30000)saveMatch();
  // Redraw clocks when a displayed second changes; update time every loop.
  if(hasMatch&&view==View::Main&&(match.gameMs/1000!=paintedGameSecond||match.turnMs/1000!=paintedTurnSecond))redraw=true;
  if(redraw&&now-lastPaint>=25)draw();
  // Yield more on static screens, without putting the chip to sleep.
  bool responsive=finger||buttonRaw||view==View::Roulette||dieAnimating;
  delay(responsive?4:16);
}
