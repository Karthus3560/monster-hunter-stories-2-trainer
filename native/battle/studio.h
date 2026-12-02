#pragma once
#include <sstream>
namespace studio {
// Main is a presentation-only shortcut page. Gameplay IDs and persisted files
// remain unchanged; all quick controls share their original settings.
inline constexpr unsigned Tabs=catalog::Tabs+1,Capacity=6,InventoryTab=6;
inline constexpr catalog::Row mainRows[]{
 {0,2,{0,1},i18n::Title0},{1,2,{0,1},i18n::Title1},
 {2,2,{0,1},i18n::Title2},{8,3,{},i18n::Title8},
 {15,2,{0,1},i18n::Title15},{40,1,{},i18n::TitleResetAll}
};
inline const char* tabName(unsigned tab){return tab==0?i18n::text(i18n::TabMain):tab<Tabs?i18n::text(catalog::tabNames[tab-1]):"";}
inline const char* title(const catalog::Row& row){return i18n::text(row.title);}
inline unsigned tabIcon(unsigned tab){return tab==0?7:tab<Tabs?catalog::tabIcons[tab-1]:0;}
inline constexpr float tabX(unsigned tab){return 458.f+148.f*tab;}
inline constexpr float tabScale=.35f;
inline std::wstring data,directory;
inline unsigned page=0,profile=0,backup=0;
inline bool autoload=true;
inline std::string notice=i18n::text(i18n::NoticeAutosave);
inline void say(unsigned id){notice=i18n::text(id);}
struct Backup{std::string id,date,summary;};
inline std::vector<Backup> backups;
inline unsigned long long requestId=0,lastPoll=0,armedUntil=0;
inline std::string armedId;
inline bool prefsRecovered=false;
inline bool atomic(const std::wstring& path,const void* bytes,unsigned size){
 auto temp=path+L".native-tmp";HANDLE file=CreateFileW(temp.c_str(),GENERIC_WRITE,0,nullptr,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);if(file==INVALID_HANDLE_VALUE)return false;
 DWORD written=0;bool ok=WriteFile(file,bytes,size,&written,nullptr)&&written==size&&FlushFileBuffers(file);CloseHandle(file);
 return ok&&MoveFileExW(temp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
}
inline bool prefsRead(const std::wstring& path,std::array<unsigned,29>& values){
 FILE* file=nullptr;_wfopen_s(&file,path.c_str(),L"rb");if(!file)return false;unsigned char bytes[161]{};auto count=fread(bytes,1,sizeof(bytes),file);fclose(file);unsigned header[3]{};memcpy(header,bytes,12);unsigned char hash[32]{};
 if(count!=160||header[0]!=0x314e534b||header[1]!=1||header[2]!=29||!runtimeguard::digest(bytes,128,hash)||memcmp(hash,bytes+128,32))return false;
 memcpy(values.data(),bytes+12,116);for(unsigned f=0;f<29;++f)if(!catalog::valid(f,values[f]))return false;return true;
}
inline bool prefsWrite(const std::wstring& path){
 unsigned char bytes[160]{};unsigned header[]{0x314e534b,1,29};memcpy(bytes,header,12);
 for(unsigned f=0;f<29;++f){unsigned value=battle::settings[f];if(!catalog::valid(f,value))return false;memcpy(bytes+12+f*4,&value,4);}
 if(!runtimeguard::digest(bytes,128,bytes+128))return false;
 std::array<unsigned,29> previous{};if(prefsRead(path,previous))CopyFileW(path.c_str(),(path+L".previous").c_str(),FALSE);
 return atomic(path,bytes,160);
}
inline bool persist(){bool ok=prefsWrite(data+L"\\last.bin");if(!ok)say(i18n::NoticeSaveFailed);return ok;}
inline void resetAll(){
 for(auto& value:battle::settings)value=0;
 if(persist())say(i18n::NoticeResetDone);
}
inline std::wstring profilePath(){return data+L"\\profiles\\slot"+std::to_wstring(profile+1)+L".bin";}
inline void restorePreferences(){
 if(!autoload){say(i18n::NoticeAutoloadDisabled);return;}
 std::array<unsigned,29> values{};bool ok=prefsRead(data+L"\\last.bin",values);if(!ok){ok=prefsRead(data+L"\\last.bin.previous",values);prefsRecovered=ok;}
 if(ok){for(unsigned f=0;f<29;++f)battle::settings[f]=values[f];if(prefsRecovered)say(i18n::NoticeRecovered);}
 else say(i18n::NoticeNoSaved);
}
// Studio follows the game's text language unless the user chose English in More tools.
inline void loadLanguage(){FILE* file=nullptr;_wfopen_s(&file,(data+L"\\studio-language.txt").c_str(),L"r");i18n::englishOnly=false;if(file){i18n::englishOnly=fgetc(file)=='E';fclose(file);}}
inline void initialize(const std::wstring& session){
 say(i18n::NoticeAutosave);directory=session;wchar_t appdata[MAX_PATH]{};GetEnvironmentVariableW(L"LOCALAPPDATA",appdata,MAX_PATH);data=std::wstring(appdata)+L"\\KinshipStudioNative\\data";
 CreateDirectoryW(data.c_str(),nullptr);CreateDirectoryW((data+L"\\profiles").c_str(),nullptr);
 FILE* file=nullptr;_wfopen_s(&file,(data+L"\\autoload.enabled").c_str(),L"r");if(file){autoload=fgetc(file)=='1';fclose(file);}
 loadLanguage();
 restorePreferences();
}
// Inventory pages: 0 home, 1 profiles, 2 backups, 3 more tools (one-time actions).
inline constexpr unsigned HomePage=0,ProfilePage=1,BackupPage=2,ToolsPage=3;
inline const catalog::Row home[]{ {20,2,{0,1},i18n::Title20},{25,2,{0,1},i18n::Title25},{29,2,{0,1},i18n::TitleRestoreLast},{30,1,{},i18n::TitleProfiles},{31,1,{},i18n::TitleBackups},{41,1,{},i18n::TitleMoreTools} };
inline const catalog::Row profiles[]{ {32,3,{},i18n::TitleSelectedProfile},{33,3,{},i18n::TitleProfileActions} };
inline const catalog::Row backupRows[]{ {35,3,{},i18n::TitleSelectedBackup},{36,1,{},i18n::TitleCreateBackup},{37,1,{},i18n::TitleVerifyBackup},{38,3,{},i18n::TitleRestoreBackup},{39,1,{},i18n::TitleReturnInventory} };
inline const catalog::Row toolRows[]{ {42,3,{},i18n::TitleAddZenny},{43,1,{},i18n::TitleRefillItems},{44,1,{},i18n::TitleRefillMaterials},{45,2,{},i18n::TitleLanguage},{39,1,{},i18n::TitleReturnInventory} };
inline constexpr int zennyAmounts[]{10000,100000,1000000};
inline const catalog::Row* rows(unsigned tab){return tab==0?mainRows:tab==InventoryTab?(page==ProfilePage?profiles:page==BackupPage?backupRows:page==ToolsPage?toolRows:home):tab<Tabs?catalog::rows[tab-1]:nullptr;}
inline unsigned count(unsigned tab){return tab==0?6u:tab==InventoryTab?(page==ProfilePage?2u:page==BackupPage||page==ToolsPage?5u:6u):tab<Tabs?catalog::counts[tab-1]:0;}
inline bool textStyle(int f){return f>=30;}
inline bool action(int f){return f==30||f==31||f==33||f==36||f==37||f==38||f==39||f==40||(f>=41&&f<=44);}
inline int selection(int f){return action(f)?-1:f==29?(autoload?1:0):f==45?(i18n::englishOnly?1:0):1;}
inline int selected(unsigned tab,unsigned row,unsigned current){
 if(row>=count(tab))return -1;const auto& r=rows(tab)[row];
 if(r.feature>=29)return static_cast<int>(selection(r.feature));
 if(catalog::adjustable(r.feature))return 1;
 for(unsigned c=0;c<r.count;++c)if(r.values[c]==current)return static_cast<int>(c);return -1;
}
inline unsigned applyChoice(unsigned tab,unsigned row,unsigned current,unsigned choice){
 if(row>=count(tab))return current;const auto& r=rows(tab)[row];
 if(r.feature<0||r.feature>=29||choice>=r.count)return current;
 return catalog::adjustable(r.feature)?catalog::numericChoice(r.feature,current,choice):r.values[choice];
}
inline void poll(){
 auto now=GetTickCount64();if(now-lastPoll<500)return;lastPoll=now;
 std::string selected=backup<backups.size()?backups[backup].id:"";std::vector<Backup> next;
 FILE* file=nullptr;_wfopen_s(&file,(data+L"\\backup-index.tsv").c_str(),L"rb");if(file){char line[512];while(fgets(line,sizeof(line),file)&&next.size()<100){std::string s=line;auto first=s.find('\t'),second=s.find('\t',first==std::string::npos?0:first+1);if(first==std::string::npos||second==std::string::npos)continue;Backup b{s.substr(0,first),s.substr(first+1,second-first-1),s.substr(second+1)};if(b.id.size()!=24||b.id.find_first_not_of("0123456789Tabcdef-")!=std::string::npos)continue;while(!b.summary.empty()&&(b.summary.back()=='\n'||b.summary.back()=='\r'))b.summary.pop_back();next.push_back(b);}fclose(file);}
 if(!selected.empty())for(unsigned i=0;i<next.size();++i)if(next[i].id==selected){backup=i;break;}backups=std::move(next);if(backup>=backups.size())backup=0;
 _wfopen_s(&file,(directory+L"\\response.tsv").c_str(),L"rb");if(file){char buffer[512]{};fread(buffer,1,511,file);fclose(file);std::string response=buffer;auto first=response.find('\t'),second=response.find('\t',first==std::string::npos?0:first+1);if(first!=std::string::npos&&second!=std::string::npos&&strtoull(response.substr(0,first).c_str(),nullptr,10)==requestId)notice=response.substr(second+1);}
}
inline void label(int f,unsigned choice,char* out,size_t size){
 using namespace i18n;
 if(f==29){copy(out,size,text(choice?ValueOn:ValueOff));return;}
 if(f==32||f==35){if(choice!=1){copy(out,size,choice?"[ + ]":"[ - ]");return;}
  if(f==32){std::array<unsigned,29> values{};format(out,size,text(SlotFormat),profile+1,prefsRead(profilePath(),values)?"":text(SlotEmpty));}
  else copy(out,size,backups.empty()?text(NoBackups):backups[backup].date.c_str());return;
 }
 if(f==42){format(out,size,"+%d",zennyAmounts[std::min(choice,2u)]);return;}
 unsigned id=f==40?ButtonResetAll:f==30||f==31||f==41?ButtonOpen:f==33?(choice==0?ButtonLoad:choice==1?ButtonSave:ButtonBack):f==36?ButtonCreate:f==37?ButtonVerify:f==38?(choice==0?ButtonArm:choice==1?ButtonConfirm:ButtonCancel):f==43||f==44?ButtonRefill:f==45?(choice?ButtonEnglish:ButtonGameLanguage):ButtonBack;
 copy(out,size,text(id));
}
inline void request(unsigned action){
 if(GetFileAttributesW((directory+L"\\request.txt").c_str())!=INVALID_FILE_ATTRIBUTES){say(i18n::NoticeWaitPrevious);return;}
 if(action!=1&&action!=4&&backups.empty()){say(i18n::NoticeNoBackupSelected);return;}
 requestId=GetTickCount64();char message[256]{};snprintf(message,sizeof(message),"KSNREQUEST1 %u %llu %llu %u %s -",GetCurrentProcessId(),runtimeguard::creation,requestId,action,(action==1||action==4)?"-":backups[backup].id.c_str());
 if(atomic(directory+L"\\request.txt",message,static_cast<unsigned>(strlen(message))))say(i18n::NoticeWorking);else say(i18n::NoticeRequestFailed);
}
inline void runTool(int f,unsigned choice){
 using battle::ToolResult;char message[256]{};
 if(f==42){int added=0,wallet=0;auto result=battle::addZenny(zennyAmounts[std::min(choice,2u)],added,wallet);
  if(result==ToolResult::Applied){i18n::format(message,sizeof(message),i18n::text(i18n::NoticeZennyAdded),added,wallet);notice=message;}
  else say(result==ToolResult::AlreadyFull?i18n::NoticeZennyFull:i18n::NoticeNeedSave);return;}
 unsigned refilled=0;auto result=f==43?battle::refillBattleItems(refilled):battle::refillMaterials(refilled);
 if(result==ToolResult::Applied){i18n::format(message,sizeof(message),i18n::text(i18n::NoticeRefilled),refilled);notice=message;}
 else say(result==ToolResult::AlreadyFull?i18n::NoticeNothingToRefill:i18n::NoticeNeedSave);
}
inline void activate(int f,unsigned choice){
 using namespace i18n;
 if(f==40)return; // UI requests the native modal; only its confirmed callback calls resetAll().
 if(f==29){autoload=choice!=0;char value=autoload?'1':'0';if(!atomic(data+L"\\autoload.enabled",&value,1))say(NoticePreferenceFailed);else say(autoload?NoticeAutoloadOn:NoticeAutoloadOff);}
 else if(f==30||f==31||f==41){page=f==30?ProfilePage:f==31?BackupPage:ToolsPage;lastPoll=0;poll();}
 else if(f==32){if(choice==0&&profile)--profile;if(choice==2&&profile<4)++profile;}
 else if(f==33){if(choice==2){page=HomePage;return;}if(choice==1){say(prefsWrite(profilePath())?NoticeProfileSaved:NoticeProfileSaveFailed);}else{std::array<unsigned,29> values{};if(!prefsRead(profilePath(),values)){say(NoticeProfileEmpty);return;}for(unsigned i=0;i<29;++i)battle::settings[i]=values[i];if(persist())say(NoticeProfileLoaded);}}
 else if(f==35){if(choice==0&&backup)--backup;if(choice==2&&backup+1<backups.size())++backup;armedUntil=0;}
 else if(f==36)request(1);
 else if(f==37)request(2);
 else if(f==38){if(choice==2){armedUntil=0;request(4);}else if(backups.empty())say(NoticeCreateBackupFirst);else if(choice==0){armedId=backups[backup].id;armedUntil=GetTickCount64()+15000;say(NoticeArmed);}else if(GetTickCount64()<armedUntil&&armedId==backups[backup].id){armedUntil=0;request(3);}else say(NoticeArmFirst);}
 else if(f==39){page=HomePage;armedUntil=0;}
 else if(f>=42&&f<=44)runTool(f,choice);
 else if(f==45){englishOnly=choice!=0;char value=englishOnly?'E':'G';if(!atomic(data+L"\\studio-language.txt",&value,1))say(NoticePreferenceFailed);else say(englishOnly?NoticeEnglish:NoticeFollowGame);}
}
inline const char* help(int f){
 using namespace i18n;
 static std::string description;
 if(f==35)description=backups.empty()?text(StudioHelpNoBackups):backups[backup].date+" | "+backups[backup].summary;
 else description=text(f==40?StudioHelpReset:f==29?StudioHelpRestoreLast:f==30?StudioHelpProfiles:f==31?StudioHelpBackups:f==32?StudioHelpSelectedProfile:f==33?StudioHelpProfileActions:f==36?StudioHelpCreateBackup:f==37?StudioHelpVerifyBackup:f==38?StudioHelpRestoreBackup:f==41?StudioHelpTools:f==42?StudioHelpZenny:f==43?StudioHelpRefillItems:f==44?StudioHelpRefillMaterials:f==45?StudioHelpLanguage:StudioHelpReturn);
 description+="\n"+notice;return description.c_str();
}
}
