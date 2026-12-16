#include "../firmware/MTGLifeCounter/MagicApp.h"
#include <cassert>
#include <cstdio>
int main(){
 magicBegin();assert(view==View::Home&&!hasMatch);draw();assert(targetN==5);
 action(11);draftPlayers=4;action(17);assert(draftLife==40);action(35);assert(view==View::Roulette);showMain();
 uint8_t colors[4];memcpy(colors,match.color,4);
 for(int i=0;i<56;i++){action(1);assert(!memcmp(colors,match.color,4));}assert(match.roundNumber==15);
 fakeMillis+=1000;clockTick();auto elapsed=match.gameMs;action(20);fakeMillis+=5000;clockTick();assert(match.gameMs==elapsed);
 action(42,50);assert(match.life[0]==-10);action(40);action(81);action(53);assert(match.commander[0][1][0]==1&&match.life[0]==-11);back();back();action(41);action(53);assert(match.poison[0]==1&&match.life[0]==-11);
 back();back();back();assert(view==View::Home);action(730);action(731);assert(view==View::PairCounter);action(700);action(701,5);assert(powerCount==-3&&toughCount==-3);back();assert(powerCount==1&&toughCount==1);action(732);action(704,3);action(705,4);assert(genericCount==-1);back();assert(genericCount==0);back();
 action(12);assert(view==View::Dice);action(91);assert(dieAnimating);action(92);assert(die==1);fakeMillis+=600;animationTick(fakeMillis);assert(!dieAnimating);back();action(13);assert(view==View::Settings);action(115);assert(!autoDim);back();assert(view==View::Home);
 for(int raw=100;raw<=4000;raw++){int p=batteryPercentFromRaw(raw);assert(p>=0&&p<=100);}
 assert(batteryPercentFromRaw(0)==-1&&batteryPercentFromMillivolts(4200)==100&&batteryPercentFromMillivolts(100)==-1);
 for(View v:{View::Home,View::ConfirmNew,View::Players,View::InitialLife,View::Main,View::Player,View::Colors,View::Sources,View::Counter,View::Dice,View::Settings,View::Stats,View::CounterMenu,View::PairCounter,View::GenericCounter}){view=v;draw();assert(targetN<=24);}
 puts("PASS: Magic-only menus, fixed colors, negative life, paused menus, commander, poison, counters, dice, settings and battery");
}
