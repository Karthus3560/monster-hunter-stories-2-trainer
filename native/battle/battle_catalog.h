#pragma once
#include <cstdio>
#include <algorithm>
#include "i18n.h"
namespace catalog {
constexpr unsigned Tabs=7, Capacity=5;
constexpr unsigned tabNames[]{i18n::TabSurvival,i18n::TabPower,i18n::TabMovement,i18n::TabExploration,i18n::TabRewards,i18n::TabInventory,i18n::TabEggHunt};
constexpr unsigned tabIcons[]{0,1,3,4,6,5,2};
// title is an i18n::Id; gameplay rows use Title0+feature.
struct Row {int feature;unsigned count;unsigned values[3];unsigned title;};
// Category order is independent from stable gameplay setting IDs.
constexpr Row rows[Tabs][Capacity]={
 {{0,2,{0,1},i18n::Title0},{1,2,{0,1},i18n::Title1},{3,2,{0,1},i18n::Title3},{9,3,{},i18n::Title9},{-1,0,{},i18n::Count}},
 {{4,3,{},i18n::Title4},{2,2,{0,1},i18n::Title2},{7,2,{0,1},i18n::Title7},{8,3,{},i18n::Title8},{5,2,{0,1},i18n::Title5}},
 {{10,3,{},i18n::Title10},{11,3,{},i18n::Title11},{12,3,{},i18n::Title12},{13,3,{},i18n::Title13},{14,3,{},i18n::Title14}},
 {{15,2,{0,1},i18n::Title15},{16,2,{0,1},i18n::Title16},{17,2,{0,1},i18n::Title17},{18,2,{0,1},i18n::Title18},{19,3,{},i18n::Title19}},
 {{6,3,{},i18n::Title6},{21,3,{},i18n::Title21},{22,3,{},i18n::Title22},{23,3,{},i18n::Title23},{24,3,{},i18n::Title24}},
 {{20,2,{0,1},i18n::Title20},{25,2,{0,1},i18n::Title25},{-1,0,{},i18n::Count},{-1,0,{},i18n::Count},{-1,0,{},i18n::Count}},
 {{26,3,{},i18n::Title26},{27,3,{},i18n::Title27},{28,2,{0,1},i18n::Title28},{-1,0,{},i18n::Count},{-1,0,{},i18n::Count}}
};
constexpr unsigned counts[]{4,5,5,5,5,2,3};
inline bool adjustable(int f){return f==26||f==27||f==4||f==6||f==8||f==9||f==19||(f>=21&&f<=24)||(f>=10&&f<15);}
inline int selection(unsigned tab,unsigned row,unsigned value){
 if(tab>=Tabs||row>=counts[tab])return -1;
 const auto& r=rows[tab][row];
 if(adjustable(r.feature))return 1;
 for(unsigned c=0;c<r.count;++c)if(r.values[c]==value)return static_cast<int>(c);
 return -1;
}
// Setting zero always means the unmodified game. Values are quarter steps for
// multipliers and five-percent steps for damage protection.
constexpr unsigned maxima[]{1,1,1,1,36,1,76,1,8,20,8,8,8,8,8,1,1,1,1,8,1,3,3,3,3,1,4,5,1};
inline bool valid(unsigned f,unsigned v){return f<29&&v<=maxima[f];}
inline unsigned step(unsigned f,unsigned v,int direction){
 if(f>=29)return 0;
 if(maxima[f]==1)return v?0:1;
 return static_cast<unsigned>(std::clamp(static_cast<int>(v)+direction,0,static_cast<int>(maxima[f])));
}
inline unsigned numericValue(unsigned f,unsigned setting){return f==9?20-std::min(setting,20u):std::min(setting,maxima[f]);}
inline unsigned numericSetting(unsigned f,unsigned value){value=std::min(value,maxima[f]);return f==9?20-value:value;}
inline unsigned numericChoice(unsigned f,unsigned setting,unsigned choice){
 if(!adjustable(f)||choice>2)return setting;
 unsigned displayed=numericValue(f,setting);
 if(choice==0&&displayed>0)--displayed;
 if(choice==2&&displayed<maxima[f])++displayed;
 return numericSetting(f,displayed);
}
inline unsigned applyChoice(unsigned tab,unsigned row,unsigned current,unsigned choice){
 if(tab>=Tabs||row>=counts[tab])return current;
 const auto& r=rows[tab][row];if(choice>=r.count)return current;
 if(adjustable(r.feature))return numericChoice(r.feature,current,choice);
 return r.values[choice];
}
inline double attack(unsigned v){return 1.0+std::min(v,36u)*.25;}
inline double exp(unsigned v){return 1.0+std::min(v,76u)*.25;}
inline float speed(unsigned v){return 1.f+std::min(v,8u)*.25f;}
inline float protection(unsigned v){return std::min(v,20u)*5.f;}
inline const char* prayerHelp(unsigned effect){return i18n::text(i18n::Prayer0+std::min(effect,8u));}
inline void label(unsigned f,unsigned v,char* out,size_t length){
 using namespace i18n;
 if(f==4||f==6||f==8||(f>=10&&f<15)){double n=f==4?attack(v):f==6?exp(v):speed(v);format(out,length,"%.2fx",n);}
 else if(f>=21&&f<=24){constexpr unsigned m[]{1,2,5,10};format(out,length,"%ux",m[std::min(v,3u)]);}
 else if(f==26)copy(out,length,text(v==0?ValueNormal:Egg1+std::min(v,4u)-1));
 else if(f==27)copy(out,length,text(v==0?ValueNormal:Den1+std::min(v,5u)-1));
 else if(f==19)copy(out,length,text(v==0?ValueOff:Effect1+std::min(v,8u)-1));
 else if(f==9)format(out,length,"%u%%",100-std::min(v,20u)*5);
 else if(f==5)copy(out,length,text(v?ValueTurn1:ValueNormal));
 else if(f==7)copy(out,length,text(v?ValueLevel3:ValueNormal));
 else copy(out,length,text(v?ValueOn:ValueOff));
}
}
