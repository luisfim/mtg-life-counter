#pragma once
// User scale 0..100 maps to a visible, non-zero backlight duty of 15..100.
inline int brightnessToHardware(int ui,bool dim=false){
 ui=ui<0?0:ui>100?100:ui;
 int physical=15+(ui*85+50)/100;
 if(dim)physical=physical*75/100;
 return physical<15?15:physical;
}
inline int brightnessFromHardware(int physical){
 physical=physical<15?15:physical>100?100:physical;
 return ((physical-15)*100+42)/85;
}
