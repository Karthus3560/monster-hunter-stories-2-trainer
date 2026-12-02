#pragma once
// One-time convenience actions from Inventory > More tools. They reuse the verified 1.6.1
// save root (image+0x1db2eb0), wallet (save+0x23ae80, capped at 9,999,999 like the Zenny
// reward controls) and inventory layout (entries at wallet+4+slot*8) already used by the
// preservation and reward features. Each write is a single compare-exchange against the
// value just observed, so a concurrent game write wins and nothing is half-applied.
namespace battle {
enum class ToolResult{Unavailable,Applied,AlreadyFull};
constexpr int WalletLimit=9999999;
constexpr size_t WalletOffset=0x23ae80;
inline bool compareExchange32(uintptr_t address,LONG expected,LONG value){
 if(address%4||!accessible(address,4,true))return false;
 __try{return InterlockedCompareExchange(reinterpret_cast<volatile LONG*>(address),value,expected)==expected;}
 __except(EXCEPTION_EXECUTE_HANDLER){return false;}
}
// Outside battle only: battle preservation and reward staging own the inventory then.
inline uintptr_t toolSave(Path& path){return compatible&&!inBattle?follow(image+0x1db2eb0,path):0;}
inline ToolResult addZenny(int amount,int& added,int& wallet){
 added=0;wallet=0;Path path;auto save=toolSave(path);int current=0;
 if(!save||amount<=0||!read(save+WalletOffset,current)||current<0||current>WalletLimit||!valid(path))return ToolResult::Unavailable;
 wallet=current;if(current==WalletLimit)return ToolResult::AlreadyFull;
 int value=static_cast<int>(std::min<long long>(WalletLimit,static_cast<long long>(current)+amount));
 if(!compareExchange32(save+WalletOffset,current,value))return ToolResult::Unavailable;
 ++writes;added=value-current;wallet=value;return ToolResult::Applied;
}
// Tops up stacks the player already owns, never adding an item. capacityOf returns the
// item's natural stack limit, or 0 for items this action must not touch.
template<class Capacity> ToolResult refillOwned(Capacity capacityOf,unsigned& refilled){
 refilled=0;Path path;auto save=toolSave(path);if(!save)return ToolResult::Unavailable;
 auto inventory=save+WalletOffset;std::array<unsigned char,4+2000*8> snapshot{};
 if(!copyRead(inventory,snapshot.data(),snapshot.size())||!valid(path))return ToolResult::Unavailable;
 for(unsigned slot=0;slot<2000;++slot){
  InventoryEntry now{};memcpy(&now,snapshot.data()+4+slot*8,4);
  if(now.id==0||now.count==0)continue;unsigned capacity=capacityOf(now.id);
  if(capacity==0||now.count>=capacity)continue;
  InventoryEntry full{now.id,static_cast<unsigned short>(capacity)};
  if(valid(path)&&replaceInventoryEntry(inventory+4+slot*8,now,full)){++writes;++refilled;}
 }
 return refilled?ToolResult::Applied:ToolResult::AlreadyFull;
}
inline ToolResult refillBattleItems(unsigned& refilled){return refillOwned([](unsigned id){auto d=battleItem(id);return d?static_cast<unsigned>(d->capacity):0u;},refilled);}
inline ToolResult refillMaterials(unsigned& refilled){return refillOwned([](unsigned id){auto d=craftItem(id);return d&&!battleItem(id)?static_cast<unsigned>(d->capacity):0u;},refilled);}
}
