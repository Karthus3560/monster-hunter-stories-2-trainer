void toolsChecks(){
 using namespace battle;auto priorImage=image;auto world=reinterpret_cast<uintptr_t>(VirtualAlloc(nullptr,0x2000000,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));require(world!=0,"allocate isolated tools world");image=world;
 auto put=[](uintptr_t a,uintptr_t v){*reinterpret_cast<uintptr_t*>(a)=v;};auto save=world+0x30000;auto wallet=reinterpret_cast<int*>(save+WalletOffset);
 put(world+0x1db2eb0,save);put(save,world+0x1000);int added=0,total=0;unsigned refilled=0;
 compatible=false;*wallet=1000;require(addZenny(10000,added,total)==ToolResult::Unavailable&&*wallet==1000,"tools refuse to write before game verification");
 compatible=true;inBattle=true;require(addZenny(10000,added,total)==ToolResult::Unavailable&&*wallet==1000&&refillBattleItems(refilled)==ToolResult::Unavailable,"tools never write during battle");
 inBattle=false;require(addZenny(10000,added,total)==ToolResult::Applied&&*wallet==11000&&added==10000&&total==11000,"Add Zenny adds once to the verified wallet");
 *wallet=9999000;require(addZenny(1000000,added,total)==ToolResult::Applied&&*wallet==WalletLimit&&added==999,"Add Zenny stops at the 9,999,999 wallet limit");
 require(addZenny(10000,added,total)==ToolResult::AlreadyFull&&*wallet==WalletLimit,"a full wallet is left unchanged");
 *wallet=-5;require(addZenny(10000,added,total)==ToolResult::Unavailable&&*wallet==-5,"an implausible wallet value is never overwritten");
 *wallet=1000;put(world+0x1db2eb0,0);require(addZenny(10000,added,total)==ToolResult::Unavailable&&*wallet==1000,"a missing save root refuses tools");put(world+0x1db2eb0,save);
 auto entry=[&](unsigned slot){return reinterpret_cast<InventoryEntry*>(save+WalletOffset+4+slot*8);};
 auto potion=battleItemDefinitions[0];const CraftItemDefinition* material=nullptr;for(const auto& d:craftItemDefinitions)if(!battleItem(d.id)){material=&d;break;}
 require(material!=nullptr,"a non-battle crafting material exists for fixtures");
 *entry(0)={potion.id,3};*entry(1)={material->id,2};*entry(2)={497,1};*entry(3)={0,0};*entry(4)={potion.id,potion.capacity};
 require(refillBattleItems(refilled)==ToolResult::Applied&&refilled==1&&entry(0)->count==potion.capacity&&entry(1)->count==2&&entry(2)->count==1&&entry(3)->id==0,"battle item refill tops up only owned battle items");
 require(refillBattleItems(refilled)==ToolResult::AlreadyFull&&refilled==0,"a second battle item refill finds nothing to change");
 require(refillMaterials(refilled)==ToolResult::Applied&&refilled==1&&entry(1)->count==material->capacity&&entry(2)->count==1&&entry(3)->count==0,"material refill tops up owned materials and skips Bottle Caps and empty slots");
 for(unsigned slot=0;slot<5;++slot)*entry(slot)={};compatible=false;
 VirtualFree(reinterpret_cast<void*>(world),0,MEM_RELEASE);image=priorImage;
}
