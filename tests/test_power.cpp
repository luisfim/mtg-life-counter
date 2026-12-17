#include "../firmware/MTGLifeCounter/MagicApp.h"
#include <cassert>
#include <cstdio>
int main(){
 store.putUChar("light",30);magicBegin();assert(view==View::Home&&!hasMatch);
 assert(brightness==18&&brightnessToHardware(brightness)==30);
#if MTG_BOARD == 0
 assert(pinWritten[46]&&pinLevels[46]==LOW&&codecBusStarted);
 assert(codecRegisters[0x0E]==0xFF&&codecRegisters[0x12]==2&&codecRegisters[0x14]==0&&codecRegisters[0x45]==1);
#else
 assert(!pinWritten[46]&&!codecBusStarted);
#endif
 assert(brightnessToHardware(0)==15&&brightnessToHardware(100)==100);
 for(int ui=0;ui<=100;ui++){
  int duty=brightnessToHardware(ui),dim=brightnessToHardware(ui,true);
  assert(duty>=15&&duty<=100&&dim>=15&&dim<=duty);
  if(ui)assert(duty>=brightnessToHardware(ui-1));
 }
 for(int old=30;old<=100;old++)assert(brightnessToHardware(brightnessFromHardware(old))==old);
 view=View::Settings;for(int i=0;i<20;i++)action(113);
 assert(brightness==0&&store.getUChar("light-ui",255)==0&&store.getUChar("light",255)==15);
 magicBegin();assert(brightness==0&&view==View::Home);
 view=View::Settings;for(int i=0;i<20;i++)action(114);assert(brightness==100&&store.getUChar("light-ui",255)==100);
 // No redundant transfers on static menus.
 view=View::Home;draw();unsigned before=presentedFrames;
 for(int i=0;i<200;i++)magicLoop();assert(presentedFrames==before);
 // Timing is elapsed-time based, including long delays, pause and wrap.
 newMatch(match,4,40);hasMatch=true;view=View::Main;lastTick=fakeMillis;
 uint64_t expected=0;
 for(uint32_t ms:{16u,999u,25u,1740u,3600123u}){fakeMillis+=ms;expected+=ms;clockTick();assert(match.gameMs==expected&&match.turnMs==expected);}
 go(View::Player);fakeMillis+=123456;clockTick();assert(match.gameMs==expected);
 back();fakeMillis+=1041;clockTick();expected+=1041;assert(match.gameMs==expected);
 action(1);assert(match.active==1&&match.turnMs==0);fakeMillis+=300015;clockTick();expected+=300015;assert(match.gameMs==expected&&match.turnMs==300015);
 lastTick=fakeMillis=UINT32_MAX-500;fakeMillis+=1500;clockTick();expected+=1500;assert(match.gameMs==expected&&match.turnMs==301515);
 match.gameMs=10990;match.turnMs=10;draw();before=presentedFrames;
 lastTick=fakeMillis;fakeMillis+=25;magicLoop();assert(presentedFrames==before+1);
 match.gameMs=10010;match.turnMs=9990;draw();before=presentedFrames;
 lastTick=fakeMillis;fakeMillis+=25;magicLoop();assert(presentedFrames==before+1);
 // Motionless non-repeatable touch keeps feedback without continuous redraw.
 view=View::Player;selected=0;draw();
 touchPacket[1]=1;touchPacket[3]=120;touchPacket[5]=110;
 touchIRQ=true;finger=false;fakeMillis+=20;pollTouch(fakeMillis);draw();
 for(int i=0;i<20;i++){fakeMillis+=20;pollTouch(fakeMillis);assert(!redraw);}
 touchPacket[1]=0;fakeMillis+=20;pollTouch(fakeMillis);assert(redraw&&!finger);
 // SpotPear display scaling is separate from the XIAO voltage curve.
 assert(batteryReferencePercentFromRaw(2410)==90&&batteryPercentFromRaw(2410)==100);
 assert(batteryDisplayPercent(0)==0&&batteryDisplayPercent(45)==50&&batteryDisplayPercent(90)==100);
 assert(batteryPercentFromRaw(0)==-1&&batteryPercentFromMillivolts(4200)==100&&batteryPercentFromMillivolts(4000)==90);
#if MTG_BOARD == 0
 fakeADC=2410;batteryTick(true);assert(batteryPercent==100);
 fakeADC=2340;for(int i=0;i<30;i++){fakeMillis+=6000;batteryTick();}assert(batteryReferencePercent==80&&batteryPercent==89);
 fakeADC=2410;for(int i=0;i<30;i++){fakeMillis+=6000;batteryTick();}assert(batteryPercent==100);
 fakeADC=1980;
#else
 fakeMillivolts=2100;batteryTick(true);assert(batteryPercent==100);
 fakeMillivolts=2000;for(int i=0;i<30;i++){fakeMillis+=6000;batteryTick();}assert(batteryPercent==90);
 fakeMillivolts=2100;for(int i=0;i<30;i++){fakeMillis+=6000;batteryTick();}assert(batteryPercent==100);
 fakeMillivolts=1650;
#endif
 for(int i=0;i<30;i++){fakeMillis+=6000;batteryTick();}assert(batteryPercent==0);
 fakeADC=0;fakeMillivolts=0;fakeMillis+=6000;batteryTick();assert(batteryPercent==-1);
 puts("PASS: elapsed clocks/pause/turns/wrap, event rendering, brightness mapping/migration/persistence, profile-specific battery scaling/convergence and unused-audio shutdown");
}
