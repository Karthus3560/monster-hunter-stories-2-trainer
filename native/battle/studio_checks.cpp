#include <Windows.h>
#include "battle_engine.h"
#include "runtime_guard.h"
#include "studio.h"
#include "sample_config.h"
#include <stdexcept>
int main(int argc,char** argv){
 if(argc==2){std::string input=argv[1];std::wstring file(input.begin(),input.end());std::array<unsigned,29> values{};bool valid=studio::prefsRead(file,values);printf("Preference verification: %s\n",valid?"valid":"invalid");return valid?0:2;}
 unsigned checks=0;auto check=[&](bool good,const char* name){if(!good){fprintf(stderr,"FAIL: %s\n",name);fflush(stdout);throw std::runtime_error(name);}++checks;printf("PASS: %s\n",name);};
 wchar_t temp[MAX_PATH]{};GetTempPathW(MAX_PATH,temp);auto root=std::wstring(temp)+L"KinshipStudioChecks-"+std::to_wstring(GetTickCount64());CreateDirectoryW(root.c_str(),nullptr);studio::data=root;studio::directory=root;CreateDirectoryW((root+L"\\profiles").c_str(),nullptr);
 for(unsigned f=0;f<29;++f)battle::settings[f]=catalog::maxima[f];check(studio::persist(),"native settings persist atomically");
 std::array<unsigned,29> values{};check(studio::prefsRead(root+L"\\last.bin",values)&&values[4]==36&&values[27]==5,"native saved settings verify and round-trip");
 battle::settings[4]=0;studio::persist();check(studio::prefsRead(root+L"\\last.bin.previous",values)&&values[4]==36,"previous valid native settings retained");
 studio::activate(30,0);check(studio::page==1&&studio::count(studio::InventoryTab)==2,"profile screen opens within existing tab");
 studio::activate(32,2);check(studio::profile==1,"native profile stepper selects second slot");studio::activate(33,1);battle::settings[4]=9;studio::activate(33,0);check(battle::settings[4]==0,"profile load restores saved choices instead of current values");
 studio::profile=4;battle::settings[4]=7;studio::activate(33,0);check(battle::settings[4]==7,"empty profile leaves current settings unchanged");
 studio::activate(33,2);check(studio::page==0&&studio::count(studio::InventoryTab)==6&&studio::rows(studio::InventoryTab)[5].feature==41,"back returns five inventory and convenience rows plus More tools");
 studio::activate(29,0);check(!studio::autoload,"automatic loading can be disabled without stopping current controls");studio::activate(29,1);check(studio::autoload,"automatic loading preference can be enabled");
 studio::activate(31,0);check(studio::page==2&&studio::count(studio::InventoryTab)==5,"backup screen opens five native rows");
 studio::backups={{"20261021T010000-1234abcd","21 Oct 04:00","5 saves"}};studio::backup=0;studio::activate(38,1);check(GetFileAttributesW((root+L"\\request.txt").c_str())==INVALID_FILE_ATTRIBUTES,"restore confirmation alone cannot queue a restore");
 studio::activate(38,0);studio::activate(38,1);check(GetFileAttributesW((root+L"\\request.txt").c_str())!=INVALID_FILE_ATTRIBUTES,"armed explicit confirmation creates restore-after-exit request");
 DeleteFileW((root+L"\\request.txt").c_str());studio::activate(38,0);studio::armedUntil=0;studio::activate(38,1);check(GetFileAttributesW((root+L"\\request.txt").c_str())==INVALID_FILE_ATTRIBUTES,"expired restore confirmation is rejected");
 studio::activate(38,0);studio::backups[0].id="20261021T020000-1234abcd";studio::activate(38,1);check(GetFileAttributesW((root+L"\\request.txt").c_str())==INVALID_FILE_ATTRIBUTES,"changing selected backup invalidates armed restore");
 studio::activate(39,0);check(studio::page==0,"backup Back returns to Inventory");
 bool labels=true;for(unsigned page=0;page<4;++page){studio::page=page;for(unsigned row=0;row<studio::count(studio::InventoryTab);++row){auto r=studio::rows(studio::InventoryTab)[row];if(r.feature<29)continue;labels&=studio::action(r.feature)?studio::selection(r.feature)==-1:studio::selection(r.feature)>=0&&static_cast<unsigned>(studio::selection(r.feature))<r.count;for(unsigned c=0;c<r.count;++c){char label[40]{};studio::label(r.feature,c,label,40);labels&=label[0]!=0;}}}check(labels,"all auxiliary native rows have valid selections and button labels");
 studio::page=0;check(studio::Tabs==8&&studio::count(0)==6&&studio::Capacity==6&&!strcmp(studio::tabName(0),"Main"),"Main opens first with five quick controls and reset row");
 const unsigned quick[]{0,1,2,8,15};bool mapping=true,sync=true;
 for(unsigned row=0;row<5;++row){auto f=quick[row];mapping&=studio::rows(0)[row].feature==static_cast<int>(f);unsigned originalTab=0,originalRow=0;
  for(unsigned tab=1;tab<studio::Tabs;++tab)for(unsigned r=0;r<studio::count(tab);++r)if(studio::rows(tab)[r].feature==static_cast<int>(f)){originalTab=tab;originalRow=r;}
  sync&=originalTab!=0;
  for(unsigned value=0;value<=catalog::maxima[f];++value){battle::settings[f]=value;sync&=studio::selected(0,row,value)==studio::selected(originalTab,originalRow,value);
   for(unsigned c=0;c<studio::rows(0)[row].count;++c)sync&=studio::applyChoice(0,row,value,c)==catalog::applyChoice(originalTab-1,originalRow,value,c);
  }
 }
 check(mapping,"Main selects only the five intended existing gameplay IDs");check(sync,"quick controls share original tab choice mapping for every value");
 bool rowsValid=true;for(unsigned tab=0;tab<studio::Tabs;++tab){rowsValid&=studio::count(tab)<=studio::Capacity;for(unsigned r=0;r<studio::count(tab);++r){auto row=studio::rows(tab)[r];rowsValid&=row.count>0&&row.count<=3;if(row.feature<29)rowsValid&=catalog::valid(row.feature,0);else rowsValid&=studio::action(row.feature)?studio::selection(row.feature)==-1:studio::selection(row.feature)>=0&&static_cast<unsigned>(studio::selection(row.feature))<row.count;}}
 check(rowsValid&&studio::count(99)==0&&studio::rows(99)==nullptr,"all eight tabs remain within six-row and three-choice bounds");
 check(studio::tabX(0)-200*studio::tabScale>330&&studio::tabX(7)+200*studio::tabScale<1670&&(studio::tabX(0)+studio::tabX(7))*.5f==976,"eight compact tabs stay centered between native Q and E prompts");
 for(unsigned f=0;f<29;++f)battle::settings[f]=catalog::maxima[f];studio::profile=0;studio::prefsWrite(studio::profilePath());
 auto backupMarker=root+L"\\keep-backup.bin";const unsigned marker=0x12345678;studio::atomic(backupMarker,&marker,4);
 studio::persist();studio::activate(40,0);
 check(battle::settings[4]==catalog::maxima[4]&&studio::prefsRead(root+L"\\last.bin",values)&&values[4]==catalog::maxima[4],"requesting Reset All cannot clear settings or saved preferences");
 studio::resetAll();bool cleared=true;for(auto& value:battle::settings)cleared&=value==0;
 check(cleared,"Main Reset All clears all29 controls including non-Main options");
 check(studio::prefsRead(root+L"\\last.bin",values)&&std::all_of(values.begin(),values.end(),[](unsigned v){return v==0;}),"Reset All persists defaults for the next launch");
 check(studio::prefsRead(studio::profilePath(),values)&&values[4]==36&&values[27]==5&&GetFileAttributesW(backupMarker.c_str())!=INVALID_FILE_ATTRIBUTES&&studio::autoload,"Reset All preserves saved profiles backups and loading preference");
 check(studio::selected(0,6,0)==-1&&studio::applyChoice(0,6,1,0)==1&&studio::applyChoice(0,3,8,2)==8,"Main rejects extra rows and battle-speed maximum stays bounded");
 check(studio::rows(0)[5].feature==40&&studio::selection(40)==-1&&studio::textStyle(40),"Reset All stays unselected so repeated activation reaches the native setter");
 for(unsigned f=0;f<29;++f)battle::settings[f]=catalog::maxima[f];studio::persist();
 for(auto& value:battle::settings)value=0;studio::autoload=true;studio::restorePreferences();
 check(battle::settings[4]==36&&battle::settings[27]==5,"startup restores validated native settings");
 for(auto& value:battle::settings)value=0;studio::autoload=false;studio::restorePreferences();
 check(battle::settings[4]==0&&studio::prefsRead(root+L"\\last.bin",values)&&values[4]==36,"starting without restored settings preserves the saved file");
 studio::autoload=true;studio::atomic(root+L"\\last.bin","bad",3);studio::restorePreferences();
 check(studio::prefsRecovered&&battle::settings[4]==0,"startup recovers previous valid settings after corruption");
 // More tools page, Studio language preference and the shared string table.
 studio::page=0;studio::activate(41,0);check(studio::page==studio::ToolsPage&&studio::count(studio::InventoryTab)==5&&studio::rows(studio::InventoryTab)[4].feature==39,"More tools opens five rows ending with Return to Inventory");
 battle::compatible=false;studio::activate(42,2);check(studio::notice==i18n::text(i18n::NoticeNeedSave),"Add Zenny without a verified game explains instead of writing");
 studio::activate(43,0);check(studio::notice==i18n::text(i18n::NoticeNeedSave),"item refill without a verified game explains instead of writing");
 studio::activate(39,0);check(studio::page==0,"tools Back returns to Inventory");
 studio::activate(45,1);check(i18n::englishOnly&&studio::selection(45)==1&&GetFileAttributesW((root+L"\\studio-language.txt").c_str())!=INVALID_FILE_ATTRIBUTES,"Studio language can be pinned to English and is saved");
 i18n::englishOnly=false;studio::loadLanguage();check(i18n::englishOnly,"saved English preference is restored at startup");
 studio::activate(45,0);check(!i18n::englishOnly&&studio::selection(45)==0,"Studio language can follow the game again");
 auto validUtf8=[](const char* s){for(auto p=reinterpret_cast<const unsigned char*>(s);*p;){unsigned n=*p<0x80?1:(*p&0xE0)==0xC0?2:(*p&0xF0)==0xE0?3:(*p&0xF8)==0xF0?4:0;if(!n)return false;for(unsigned i=1;i<n;++i)if((p[i]&0xC0)!=0x80)return false;p+=n;}return true;};
 auto specifiers=[](const char* s){std::string out;for(;*s;++s)if(*s=='%'&&s[1]&&strchr("dusf%",s[1])){out+=s[1];++s;}return out;};
 bool table=true;for(unsigned id=0;id<i18n::Count;++id){table&=i18n::table[id][i18n::En]&&*i18n::table[id][i18n::En]||id==i18n::SlotEmpty;for(unsigned l=0;l<i18n::Languages;++l){auto t=i18n::table[id][l];table&=t&&validUtf8(t)&&specifiers(t)==specifiers(i18n::table[id][i18n::En]);}}
 check(table,"every Studio string has English, valid UTF-8 and matching format specifiers in all languages");
 const unsigned uiLanguages[]{i18n::Ja,i18n::ZhHans,i18n::ZhHant,i18n::Ko};bool translated=true;
 for(auto l:uiLanguages){i18n::game=l;translated&=strcmp(studio::tabName(0),i18n::table[i18n::TabMain][i18n::En])!=0&&strcmp(catalog::prayerHelp(3),i18n::table[i18n::Prayer3][i18n::En])!=0;char label[128]{};catalog::label(26,4,label,sizeof(label));translated&=strcmp(label,"Rainbow")!=0&&validUtf8(label);}
 i18n::englishOnly=true;translated&=!strcmp(studio::tabName(0),"Main");i18n::englishOnly=false;i18n::game=i18n::Languages+3;translated&=!strcmp(studio::tabName(0),"Main");i18n::game=i18n::En;
 check(translated,"Studio follows Japanese, Chinese and Korean game text, with English override and fallback");
 bool fits=true;for(auto l:uiLanguages)for(unsigned id=0;id<i18n::Count;++id)for(size_t size:{8,13,40}){char small[64]{};i18n::copy(small,size,i18n::table[id][l]);fits&=validUtf8(small)&&strlen(small)<size;}
 check(fits,"truncated localized text never ends in a partial UTF-8 character");
 bool menus=sizeof(kMenuTexts)/sizeof(kMenuTexts[0])==14;
 for(const auto& m:kMenuTexts){menus&=strlen(m.hash)==64&&m.size>m.title.offset&&m.size>m.description.offset&&strlen(m.title.modified)<=strlen(m.title.original)&&strlen(m.description.modified)<=strlen(m.description.original)&&validUtf8(m.title.original)&&validUtf8(m.title.modified)&&validUtf8(m.description.modified);
  for(const auto& other:kMenuTexts)if(&other!=&m)menus&=strcmp(m.code,other.code)!=0&&strcmp(m.hash,other.hash)!=0;}
 menus&=!strcmp(kMenuTexts[0].code,"eng")&&!strcmp(kMenuTexts[0].hash,"BD02CD7AA46356642264F4650C64DC583A4371B27A607D77D8E66FAADE5AA351")&&kMenuTexts[0].size==38087;
 for(const char* code:{"jpn","chS","chT","kor"}){bool found=false;for(const auto& m:kMenuTexts)if(!strcmp(m.code,code))found=i18n::fromUi(m.ui)!=i18n::En;menus&=found;}
 check(menus,"menu text table covers all 14 game languages with in-place relabels that fit");
 printf("%u native Studio checks passed.\n",checks);return 0;
}
