#pragma once
// Verified board reference: ADC1 channel 0 / GPIO1, 12 dB, 12 bits.
// Raw lookup matches upstream SpotPear PowerManager; estimate, not fuel gauge.
inline int batteryReferencePercentFromRaw(int raw){
 const int points[]={1980,2081,2163,2250,2340,2480};
 if(raw<100||raw>4000)return -1;
 if(raw<=points[0])return 0;if(raw>=points[5])return 100;
 for(int i=0;i<5;i++)if(raw<points[i+1])return i*20+(raw-points[i])*20/(points[i+1]-points[i]);
 return -1;
}
// Display calibration from the original SpotPear: its previous 90% is full.
// This scaling is not applied to the proposed XIAO millivolt curve.
constexpr int SPOTPEAR_FULL_REFERENCE_PERCENT=90;
inline int batteryDisplayPercent(int reference){
 if(reference<0)return -1;
 int percent=(reference*100+SPOTPEAR_FULL_REFERENCE_PERCENT/2)/SPOTPEAR_FULL_REFERENCE_PERCENT;
 return percent>100?100:percent;
}
inline int batteryPercentFromRaw(int raw){return batteryDisplayPercent(batteryReferencePercentFromRaw(raw));}
inline int batteryPercentFromMillivolts(int mv){
 const int points[]={3300,3500,3650,3750,3850,4000,4200};
 const int levels[]={0,10,25,50,70,90,100};
 if(mv<2000||mv>4500)return -1;
 if(mv<=points[0])return 0;if(mv>=points[6])return 100;
 for(int i=0;i<6;i++)if(mv<points[i+1])return levels[i]+(mv-points[i])*(levels[i+1]-levels[i])/(points[i+1]-points[i]);
 return -1;
}
int batteryReferencePercent=-1;
int batteryPercent=-1;uint32_t batterySampleAt=0;
void batteryTick(bool force=false){
 if(!force&&millis()-batterySampleAt<6000)return;
 batterySampleAt=millis();int sum=0;
#if MTG_BOARD == 0
 for(int i=0;i<16;i++)sum+=analogRead(BATTERY_ADC);
 int next=batteryReferencePercentFromRaw(sum/16);
#else
 for(int i=0;i<16;i++)sum+=analogReadMilliVolts(BATTERY_ADC);
 int next=batteryPercentFromMillivolts((int)((sum/16)*DIY_BATTERY_DIVIDER));
#endif
 if(next<0)batteryReferencePercent=-1;
 else if(force||batteryReferencePercent<0)batteryReferencePercent=next;
 else{
  int difference=next-batteryReferencePercent;
  // Converge at the ends instead of stalling due to integer rounding.
  batteryReferencePercent=(difference>=-2&&difference<=2)?next:(batteryReferencePercent*2+next)/3;
 }
#if MTG_BOARD == 0
 batteryPercent=batteryDisplayPercent(batteryReferencePercent);
#else
 batteryPercent=batteryReferencePercent;
#endif
}
void batteryBegin(){analogReadResolution(12);analogSetPinAttenuation(BATTERY_ADC,ADC_11db);batteryTick(true);}
void drawBattery(){
 fb.fillRoundRect(85,5,70,15,3,INK);fb.drawRect(91,9,12,6,PAPER);fb.fillRect(103,11,2,2,PAPER);
 if(batteryPercent>=0)fb.fillRect(93,11,batteryPercent*8/100,2,PAPER);
 label(127,12,batteryPercent<0?String("--% "):String(batteryPercent)+"%",1);
}
