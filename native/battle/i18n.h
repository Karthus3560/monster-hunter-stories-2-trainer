#pragma once
// Studio's own UI text, in one table. Columns: English, Japanese, Simplified Chinese,
// Traditional Chinese, Korean. Studio follows the game's text language (detected from the
// verified menu resource), so every string here is drawn with a game font that has its glyphs.
// Missing or unsupported languages fall back to English. Compiled with /utf-8.
// Translations are concise UI copy; native-speaker corrections are welcome (edit only this file).
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include <cstring>
namespace i18n {
enum Language:unsigned{En,Ja,ZhHans,ZhHant,Ko,Languages};
inline constexpr const char* languageCodes[Languages]{"en","ja","zh-Hans","zh-Hant","ko"};

#define KS_TEXT(X) \
 X(TabMain,"Main","メイン","主页","主頁","메인") \
 X(TabSurvival,"Survival","サバイバル","生存","生存","생존") \
 X(TabPower,"Power","強化","强化","強化","강화") \
 X(TabMovement,"Movement","移動","移动","移動","이동") \
 X(TabExploration,"Exploration","探索","探索","探索","탐험") \
 X(TabRewards,"Rewards","報酬","奖励","獎勵","보상") \
 X(TabInventory,"Inventory","所持品","物品","物品","소지품") \
 X(TabEggHunt,"Egg Hunt","タマゴ探し","寻蛋","尋蛋","알 찾기") \
 \
 X(Title0,"Rider health","ライダーのHP","骑士HP","騎士HP","라이더 HP") \
 X(Title1,"Monstie health","オトモンのHP","随行兽HP","隨行獸HP","오토몬 HP") \
 X(Title2,"Full Kinship","絆ゲージ満タン","羁绊全满","羈絆全滿","유대 가득") \
 X(Title3,"Party hearts","ハート","队伍心数","隊伍愛心","파티 하트") \
 X(Title4,"Attack multiplier","攻撃力倍率","攻击倍率","攻擊倍率","공격력 배율") \
 X(Title5,"Turn counter","ターン数","回合计数","回合計數","턴 카운터") \
 X(Title6,"Battle EXP","バトル経験値","战斗经验","戰鬥經驗","전투 경험치") \
 X(Title7,"Kinship attack level","絆技レベル","羁绊技等级","羈絆技等級","유대 기술 레벨") \
 X(Title8,"Battle speed","バトル速度","战斗速度","戰鬥速度","전투 속도") \
 X(Title9,"Damage taken","被ダメージ","所受伤害","所受傷害","받는 대미지") \
 X(Title10,"Walking & running","徒歩・走り","步行与奔跑","步行與奔跑","걷기·달리기") \
 X(Title11,"Mounted speed","騎乗速度","骑乘速度","騎乘速度","탑승 속도") \
 X(Title12,"Flying speed","飛行速度","飞行速度","飛行速度","비행 속도") \
 X(Title13,"Swimming speed","泳ぎ速度","游泳速度","游泳速度","수영 속도") \
 X(Title14,"Egg carrying speed","タマゴ運搬速度","运蛋速度","運蛋速度","알 운반 속도") \
 X(Title15,"Map radar","マップレーダー","地图雷达","地圖雷達","지도 레이더") \
 X(Title16,"4x gathering range","採取範囲4倍","4倍采集范围","4倍採集範圍","채집 범위 4배") \
 X(Title17,"Faster gathering","高速採取","快速采集","快速採集","빠른 채집") \
 X(Title18,"100% retreat","確定で巣に逃走","100%逃回巢穴","100%逃回巢穴","100% 둥지 도주") \
 X(Title19,"Prayer Pot effect","祈りのポット効果","祈愿壶效果","祈願壺效果","기도 항아리 효과") \
 X(Title20,"Preserve battle items","バトルアイテム保持","保留战斗道具","保留戰鬥道具","전투 아이템 유지") \
 X(Title21,"Gathering multiplier","採取倍率","采集倍率","採集倍率","채집 배율") \
 X(Title22,"Battle loot multiplier","バトル報酬倍率","战斗掉落倍率","戰鬥掉落倍率","전투 보상 배율") \
 X(Title23,"Chest item multiplier","宝箱アイテム倍率","宝箱道具倍率","寶箱道具倍率","상자 아이템 배율") \
 X(Title24,"Zenny reward multiplier","ゼニー報酬倍率","金钱奖励倍率","金錢獎勵倍率","제니 보상 배율") \
 X(Title25,"Preserve crafting materials","生産素材保持","保留生产素材","保留生產素材","제작 소재 유지") \
 X(Title26,"Egg quality","タマゴの品質","蛋品质","蛋品質","알 품질") \
 X(Title27,"Den rarity","巣のレア度","巢穴稀有度","巢穴稀有度","둥지 희귀도") \
 X(Title28,"Prevent empty pulls","空振り防止","防止取蛋落空","防止取蛋落空","빈손 방지") \
 X(TitleRestoreLast,"Restore last settings","前回の設定を復元","恢复上次设置","恢復上次設定","지난 설정 복원") \
 X(TitleProfiles,"Settings profiles","設定プロファイル","设置方案","設定方案","설정 프로필") \
 X(TitleBackups,"Save backups","セーブのバックアップ","存档备份","存檔備份","세이브 백업") \
 X(TitleSelectedProfile,"Selected profile","選択中のプロファイル","当前方案","目前方案","선택한 프로필") \
 X(TitleProfileActions,"Profile actions","プロファイル操作","方案操作","方案操作","프로필 작업") \
 X(TitleSelectedBackup,"Selected backup","選択中のバックアップ","当前备份","目前備份","선택한 백업") \
 X(TitleCreateBackup,"Create a save backup","バックアップを作成","创建存档备份","建立存檔備份","세이브 백업 만들기") \
 X(TitleVerifyBackup,"Verify selected backup","バックアップを検証","校验所选备份","驗證所選備份","선택한 백업 검증") \
 X(TitleRestoreBackup,"Restore after exiting game","終了後に復元","退出游戏后恢复","結束遊戲後恢復","게임 종료 후 복원") \
 X(TitleReturnInventory,"Return to Inventory","所持品に戻る","返回物品","返回物品","소지품으로 돌아가기") \
 X(TitleResetAll,"Reset all options","すべてリセット","重置全部选项","重設全部選項","모든 옵션 초기화") \
 X(TitleMoreTools,"More tools","その他のツール","更多工具","更多工具","추가 도구") \
 X(TitleAddZenny,"Add Zenny","ゼニーを追加","增加金钱","增加金錢","제니 추가") \
 X(TitleRefillItems,"Refill battle items","バトルアイテム補充","补满战斗道具","補滿戰鬥道具","전투 아이템 보충") \
 X(TitleRefillMaterials,"Refill owned materials","所持素材を補充","补满已有素材","補滿已有素材","보유 소재 보충") \
 X(TitleLanguage,"Studio language","Studioの言語","Studio语言","Studio語言","Studio 언어") \
 \
 X(Help0,"Keep Rider and battle buddy at 9999 HP during battle.","バトル中、ライダーとバディのHPを9999に保ちます。","战斗中将骑士与战斗伙伴的HP保持在9999。","戰鬥中將騎士與戰鬥夥伴的HP維持在9999。","전투 중 라이더와 버디의 HP를 9999로 유지합니다.") \
 X(Help1,"Keep allied Monsties at 9999 HP during battle.","バトル中、味方オトモンのHPを9999に保ちます。","战斗中将己方随行兽的HP保持在9999。","戰鬥中將我方隨行獸的HP維持在9999。","전투 중 아군 오토몬의 HP를 9999로 유지합니다.") \
 X(Help2,"Refill normal and mounted Kinship for both allied parties.","味方両チームの絆ゲージ（通常・騎乗時）を満タンにします。","为己方两支队伍补满羁绊值（普通与骑乘）。","為我方兩支隊伍補滿羈絆值（一般與騎乘）。","아군 양 팀의 유대 게이지(일반·탑승)를 가득 채웁니다.") \
 X(Help3,"Keep both allied parties at three hearts during battle.","バトル中、味方両チームのハートを3つに保ちます。","战斗中将己方两支队伍的心数保持为3。","戰鬥中將我方兩支隊伍的愛心數維持為3。","전투 중 아군 양 팀의 하트를 3개로 유지합니다.") \
 X(Help4,"Adjust attack from 1x to 10x in 0.25x steps. Final damage depends on defense.","攻撃力を1〜10倍（0.25倍刻み）で調整します。最終ダメージは防御力に左右されます。","以0.25倍为单位将攻击力调整为1～10倍。最终伤害受防御力影响。","以0.25倍為單位將攻擊力調整為1～10倍。最終傷害受防禦力影響。","공격력을 1~10배(0.25배 단위)로 조정합니다. 최종 대미지는 방어력에 따라 달라집니다.") \
 X(Help5,"Normal progression or hold turn 1. Disabling resumes the counter.","通常進行か、ターン1で固定します。オフにするとカウントが再開します。","正常推进或固定在第1回合。关闭后恢复计数。","正常推進或固定在第1回合。關閉後恢復計數。","정상 진행 또는 1턴 고정. 끄면 턴 카운트가 다시 진행됩니다.") \
 X(Help6,"Adjust EXP from 1x to 20x in 0.25x steps. Set before defeating enemies.","経験値を1〜20倍（0.25倍刻み）で調整します。敵を倒す前に設定してください。","以0.25倍为单位将经验值调整为1～20倍。请在击败敌人前设置。","以0.25倍為單位將經驗值調整為1～20倍。請在擊敗敵人前設定。","경험치를 1~20배(0.25배 단위)로 조정합니다. 적을 쓰러뜨리기 전에 설정하세요.") \
 X(Help7,"Maintain mounted Level 3. Full Kinship is a separate control.","騎乗時のレベル3を維持します。絆ゲージ満タンは別の項目です。","维持骑乘时的3级状态。补满羁绊为单独选项。","維持騎乘時的3級狀態。補滿羈絆為獨立選項。","탑승 시 레벨 3을 유지합니다. 유대 게이지 충전은 별도 항목입니다.") \
 X(Help8,"Adjust battle speed from 1x to 3x in 0.25x steps. Normal speed outside battle.","バトル速度を1〜3倍（0.25倍刻み）で調整します。バトル外は通常速度です。","以0.25倍为单位将战斗速度调整为1～3倍。战斗外为正常速度。","以0.25倍為單位將戰鬥速度調整為1～3倍。戰鬥外為正常速度。","전투 속도를 1~3배(0.25배 단위)로 조정합니다. 전투 밖에서는 기본 속도입니다.") \
 X(Help9,"Adjust damage taken from 100% to 0% in 5% steps. Applies NEXT battle; disable before saving.","被ダメージを100%〜0%（5%刻み）で調整します。次のバトルから適用。セーブ前にオフにしてください。","以5%为单位将所受伤害调整为100%～0%。下一场战斗生效；存档前请关闭。","以5%為單位將所受傷害調整為100%～0%。下一場戰鬥生效；存檔前請關閉。","받는 대미지를 100%~0%(5% 단위)로 조정합니다. 다음 전투부터 적용되며, 저장 전에 끄세요.") \
 X(Help10,"Adjust on-foot speed from 1x to 3x in 0.25x steps. Set 1x to restore normal speed.","徒歩の移動速度を1〜3倍（0.25倍刻み）で調整します。1倍で通常速度に戻ります。","以0.25倍为单位将步行速度调整为1～3倍。设为1倍即恢复正常。","以0.25倍為單位將步行速度調整為1～3倍。設為1倍即恢復正常。","도보 이동 속도를 1~3배(0.25배 단위)로 조정합니다. 1배로 설정하면 원래 속도로 돌아갑니다.") \
 X(Help11,"Adjust ground riding and Dash speed from 1x to 3x. Does not change battle speed.","地上騎乗とダッシュの速度を1〜3倍で調整します。バトル速度は変わりません。","将地面骑乘与冲刺速度调整为1～3倍。不影响战斗速度。","將地面騎乘與衝刺速度調整為1～3倍。不影響戰鬥速度。","지상 탑승 및 대시 속도를 1~3배로 조정합니다. 전투 속도는 바뀌지 않습니다.") \
 X(Help12,"Adjust flight speed from 1x to 3x. Flight must be unlocked; take off to apply.","飛行速度を1〜3倍で調整します。飛行の解放が必要です。飛び立つと適用されます。","将飞行速度调整为1～3倍。需已解锁飞行；起飞后生效。","將飛行速度調整為1～3倍。需已解鎖飛行；起飛後生效。","비행 속도를 1~3배로 조정합니다. 비행이 해금되어 있어야 하며, 이륙하면 적용됩니다.") \
 X(Help13,"Adjust water riding speed from 1x to 3x. Swimming must already be unlocked.","水上騎乗の速度を1〜3倍で調整します。泳ぎの解放が必要です。","将水上骑乘速度调整为1～3倍。需已解锁游泳。","將水上騎乘速度調整為1～3倍。需已解鎖游泳。","수상 탑승 속도를 1~3배로 조정합니다. 수영이 해금되어 있어야 합니다.") \
 X(Help14,"Adjust egg carrying speed from 1x to 3x. Set 1x to restore normal speed.","タマゴ運搬中の速度を1〜3倍で調整します。1倍で通常速度に戻ります。","将搬运蛋时的速度调整为1～3倍。设为1倍即恢复正常。","將搬運蛋時的速度調整為1～3倍。設為1倍即恢復正常。","알 운반 속도를 1~3배로 조정합니다. 1배로 설정하면 원래 속도로 돌아갑니다.") \
 X(Help15,"Reveal loaded material, egg and monster map markers in the current field.","現在のフィールドで読み込まれた素材・タマゴ・モンスターをマップに表示します。","在地图上显示当前区域已加载的素材、蛋与怪物标记。","在地圖上顯示目前區域已載入的素材、蛋與魔物標記。","현재 필드에 로드된 소재·알·몬스터를 지도에 표시합니다.") \
 X(Help16,"Reach ordinary plants, ore and insects from four times farther away. Eggs and chests stay normal.","通常の植物・鉱石・虫を4倍の距離から採取できます。タマゴと宝箱は通常どおりです。","可在4倍距离外采集普通植物、矿石与虫类。蛋与宝箱不变。","可在4倍距離外採集一般植物、礦石與蟲類。蛋與寶箱不變。","일반 식물·광석·곤충을 4배 먼 거리에서 채집합니다. 알과 상자는 그대로입니다.") \
 X(Help17,"Play manual plant, ore and insect gathering animations at 4x speed. Press the normal gather button.","植物・鉱石・虫の採取モーションを4倍速で再生します。通常どおり採取ボタンを押してください。","以4倍速播放植物、矿石与虫类的采集动作。照常按下采集键即可。","以4倍速播放植物、礦石與蟲類的採集動作。照常按下採集鍵即可。","식물·광석·곤충 채집 모션을 4배속으로 재생합니다. 평소처럼 채집 버튼을 누르세요.") \
 X(Help18,"Defeated monsters retreat whenever allowed. Boss and story restrictions still apply. Enable before defeat.","倒したモンスターが可能な限り巣へ逃げ帰ります。ボスやストーリーの制限は有効です。倒す前にオンにしてください。","被击败的怪物在允许时必定逃回巢穴。首领与剧情限制仍然有效。请在击败前开启。","被擊敗的魔物在允許時必定逃回巢穴。頭目與劇情限制仍然有效。請在擊敗前開啟。","쓰러뜨린 몬스터가 가능한 경우 항상 둥지로 도망칩니다. 보스·스토리 제한은 유지됩니다. 쓰러뜨리기 전에 켜세요.") \
 X(Help19,"Choose a permanent prayer; pot level sets its strength. Off restores the previous prayer. Separate from damage protection.","常時有効な祈りを選びます。効果の強さはポットのレベルで決まります。オフで以前の祈りに戻ります。","选择持续生效的祈愿；强度取决于祈愿壶等级。关闭后恢复之前的祈愿。","選擇持續生效的祈願；強度取決於祈願壺等級。關閉後恢復之前的祈願。","상시 유지할 기도를 고릅니다. 효과 강도는 항아리 레벨에 따릅니다. 끄면 이전 기도로 돌아갑니다.") \
 X(Help20,"Keep ordinary healing and support items after battle use, using the desktop trainer method. Enable before using an item. Field and Growth use stay normal.","バトル中に使った通常の回復・補助アイテムが減りません。使用前にオンにしてください。フィールドでの使用は通常どおりです。","战斗中使用的普通回复与辅助道具不会减少。请在使用前开启。野外使用照常消耗。","戰鬥中使用的一般回復與輔助道具不會減少。請在使用前開啟。野外使用照常消耗。","전투 중 사용한 일반 회복·보조 아이템이 줄지 않습니다. 사용 전에 켜세요. 필드 사용은 평소대로입니다.") \
 X(Help21,"Choose normal, 2x, 5x or 10x ordinary gathered materials. Enable before collecting. Battle and chest loot have separate controls.","採取で得る通常素材を通常・2倍・5倍・10倍から選びます。採取前にオンにしてください。バトル報酬と宝箱は別項目です。","采集所得普通素材可选正常、2倍、5倍或10倍。请在采集前开启。战斗与宝箱奖励为单独选项。","採集所得一般素材可選正常、2倍、5倍或10倍。請在採集前開啟。戰鬥與寶箱獎勵為獨立選項。","채집으로 얻는 일반 소재를 기본·2배·5배·10배 중에서 고릅니다. 채집 전에 켜세요. 전투·상자 보상은 별도 항목입니다.") \
 X(Help22,"Choose normal, 2x, 5x or 10x ordinary monster item rewards. Enable before defeating enemies.","モンスターから得る通常アイテム報酬を通常・2倍・5倍・10倍から選びます。敵を倒す前にオンにしてください。","怪物掉落的普通道具奖励可选正常、2倍、5倍或10倍。请在击败敌人前开启。","魔物掉落的一般道具獎勵可選正常、2倍、5倍或10倍。請在擊敗敵人前開啟。","몬스터에게서 얻는 일반 아이템 보상을 기본·2배·5배·10배 중에서 고릅니다. 적을 쓰러뜨리기 전에 켜세요.") \
 X(Help23,"Multiply ordinary item rewards from supported chests. Enable before approaching or opening. Equipment, eggs, Bottle Caps and quest keys stay normal.","対応する宝箱の通常アイテム報酬を増やします。近づく・開ける前にオンにしてください。装備・タマゴ・王冠・クエスト用アイテムは対象外です。","增加受支持宝箱中的普通道具奖励。请在靠近或打开前开启。装备、蛋、瓶盖与任务道具不变。","增加受支援寶箱中的一般道具獎勵。請在靠近或開啟前開啟。裝備、蛋、瓶蓋與任務道具不變。","지원되는 상자의 일반 아이템 보상을 늘립니다. 다가가거나 열기 전에 켜세요. 장비·알·병뚜껑·퀘스트 아이템은 그대로입니다.") \
 X(Help24,"Multiply earned Zenny when closing battle, quest or expedition results. Supported Zenny chests also scale. Purchases, sales and costs stay normal.","バトル・クエスト・派遣の結果画面で得るゼニーを増やします。対応するゼニー宝箱も対象です。購入・売却・費用は通常どおりです。","在关闭战斗、任务或派遣结算时增加获得的金钱。受支持的金钱宝箱同样生效。购买、出售与花费不变。","在關閉戰鬥、任務或派遣結算時增加獲得的金錢。受支援的金錢寶箱同樣生效。購買、出售與花費不變。","전투·퀘스트·파견 결과를 닫을 때 얻는 제니를 늘립니다. 지원되는 제니 상자도 적용됩니다. 구매·판매·비용은 그대로입니다.") \
 X(Help25,"Restore ordinary ingredients consumed when closing Combine or committing equipment crafting/upgrades. Own the required materials first. Zenny costs remain normal.","調合の終了時や装備の生産・強化の確定時に消費した通常素材を元に戻します。必要な素材は事前に所持してください。ゼニーの費用は通常どおりです。","在关闭调合或确认装备生产/强化时，返还消耗的普通素材。需先持有所需素材。金钱花费不变。","在關閉調合或確認裝備生產／強化時，返還消耗的一般素材。需先持有所需素材。金錢花費不變。","조합을 닫거나 장비 제작·강화를 확정할 때 소모된 일반 소재를 되돌립니다. 필요한 소재를 먼저 보유하세요. 제니 비용은 그대로입니다.") \
 X(Help26,"Choose normal odds, boosted odds, highest available quality or Rainbow. Applies when eggs are generated in solo nests; Rainbow does not guarantee a Rainbow Gene.","タマゴの品質を通常・確率アップ・最高品質・虹色から選びます。ソロの巣でタマゴが生成されるときに適用。虹色でも虹色遺伝子は保証されません。","蛋品质可选正常、提高概率、最高品质或彩虹。在单人巢穴生成蛋时生效；彩虹不保证彩虹基因。","蛋品質可選正常、提高機率、最高品質或彩虹。在單人巢穴生成蛋時生效；彩虹不保證彩虹基因。","알 품질을 기본·확률 증가·최고 품질·무지개 중에서 고릅니다. 솔로 둥지에서 알이 생성될 때 적용되며, 무지개라도 무지개 유전자는 보장되지 않습니다.") \
 X(Help27,"Change newly generated field dens. Boosts respect unlocked den types; All rare selects rare dens, Best unlocked selects the highest unlocked tier. Travel to regenerate dens.","新しく生成される巣を変更します。強化は解放済みの巣のみが対象。「すべてレア」はレアな巣、「解放済み最高」は解放済みの最上位を選びます。移動すると巣が再生成されます。","改变新生成的野外巢穴。提升仅限已解锁的巢穴类型；“全部稀有”选择稀有巢穴，“已解锁最佳”选择已解锁的最高等级。移动后巢穴会重新生成。","改變新生成的野外巢穴。提升僅限已解鎖的巢穴類型；「全部稀有」選擇稀有巢穴，「已解鎖最佳」選擇已解鎖的最高等級。移動後巢穴會重新生成。","새로 생성되는 둥지를 바꿉니다. 해금된 둥지 종류만 대상이며, '모두 희귀'는 희귀 둥지를, '해금된 최고'는 해금된 최상위 등급을 고릅니다. 이동하면 둥지가 다시 생성됩니다.") \
 X(Help28,"Disable the solo nest empty-pull chance. Off restores stock chances. Does not add egg slots or change monster species.","ソロの巣でタマゴが空振りする確率をなくします。オフで元の確率に戻ります。タマゴの数や種類は変わりません。","取消单人巢穴中取蛋落空的概率。关闭后恢复原概率。不会增加蛋的数量或改变怪物种类。","取消單人巢穴中取蛋落空的機率。關閉後恢復原機率。不會增加蛋的數量或改變魔物種類。","솔로 둥지에서 알을 꺼내지 못하는 확률을 없앱니다. 끄면 원래 확률로 돌아갑니다. 알 개수나 몬스터 종류는 바뀌지 않습니다.") \
 \
 X(Prayer0,"Off: stop maintaining a prayer and restore your previous Prayer Pot effect.","オフ：祈りの維持をやめ、以前の祈りのポットの効果に戻します。","关闭：停止维持祈愿，恢复之前的祈愿壶效果。","關閉：停止維持祈願，恢復之前的祈願壺效果。","끄기: 기도 유지를 멈추고 이전 기도 항아리 효과로 되돌립니다.") \
 X(Prayer1,"Training: increases EXP earned from battles, helping your party level up faster.","修練：バトルで得る経験値が増え、レベルが上がりやすくなります。","修炼：增加战斗获得的经验值，帮助队伍更快升级。","修練：增加戰鬥獲得的經驗值，幫助隊伍更快升級。","수련: 전투에서 얻는 경험치가 늘어 더 빨리 레벨업합니다.") \
 X(Prayer2,"Gathering: improves your chance of finding rare items at gathering points.","採取：採取ポイントでレアアイテムが見つかりやすくなります。","采集：提高在采集点获得稀有道具的概率。","採集：提高在採集點獲得稀有道具的機率。","채집: 채집 포인트에서 희귀 아이템을 찾을 확률이 오릅니다.") \
 X(Prayer3,"Finding: improves your chance of finding eggs with rare genes. Does not guarantee a Rainbow Gene.","探索：レアな遺伝子を持つタマゴが見つかりやすくなります。虹色遺伝子は保証されません。","探索：提高找到带有稀有基因的蛋的概率。不保证彩虹基因。","探索：提高找到帶有稀有基因的蛋的機率。不保證彩虹基因。","탐색: 희귀 유전자를 가진 알을 찾을 확률이 오릅니다. 무지개 유전자는 보장되지 않습니다.") \
 X(Prayer4,"Lucky: adds battle-result bonus points, helping you earn better battle rewards.","幸運：バトル結果のボーナスが加算され、より良い報酬を得やすくなります。","幸运：增加战斗结算的奖励分数，更容易获得好奖励。","幸運：增加戰鬥結算的獎勵分數，更容易獲得好獎勵。","행운: 전투 결과 보너스가 더해져 더 좋은 보상을 얻기 쉬워집니다.") \
 X(Prayer5,"Kinship: increases how quickly the Kinship Gauge fills during battle.","絆：バトル中に絆ゲージがたまりやすくなります。","羁绊：战斗中羁绊量表积累得更快。","羈絆：戰鬥中羈絆量表累積得更快。","유대: 전투 중 유대 게이지가 더 빨리 찹니다.") \
 X(Prayer6,"Adamant: reduces damage received from enemy attacks in battle.","堅牢：バトル中に受けるダメージが減ります。","坚固：减少战斗中受到的伤害。","堅固：減少戰鬥中受到的傷害。","견고: 전투 중 받는 대미지가 줄어듭니다.") \
 X(Prayer7,"Might: increases the damage your party deals to enemies in battle.","剛力：バトル中に与えるダメージが増えます。","力量：增加战斗中对敌人造成的伤害。","力量：增加戰鬥中對敵人造成的傷害。","힘: 전투 중 적에게 주는 대미지가 늘어납니다.") \
 X(Prayer8,"Recovery: restores some HP each turn during battle.","回復：バトル中、毎ターンHPが少し回復します。","恢复：战斗中每回合恢复少量HP。","恢復：戰鬥中每回合恢復少量HP。","회복: 전투 중 매 턴 HP가 조금 회복됩니다.") \
 X(PrayerStrength,"Effect strength depends on your Prayer Pot level.","効果の強さは祈りのポットのレベルで決まります。","效果强度取决于祈愿壶等级。","效果強度取決於祈願壺等級。","효과 강도는 기도 항아리 레벨에 따라 달라집니다.") \
 \
 X(ValueOn,"On","オン","开启","開啟","켜기") \
 X(ValueOff,"Off","オフ","关闭","關閉","끄기") \
 X(ValueNormal,"Normal","通常","正常","正常","기본") \
 X(ValueTurn1,"Turn 1","ターン1","第1回合","第1回合","1턴") \
 X(ValueLevel3,"Level 3","レベル3","3级","3級","레벨 3") \
 X(Egg1,"Lucky","確率アップ","概率提升","機率提升","확률 증가") \
 X(Egg2,"Very lucky","確率大アップ","概率大幅提升","機率大幅提升","확률 대폭 증가") \
 X(Egg3,"Best available","最高品質","最高品质","最高品質","최고 품질") \
 X(Egg4,"Rainbow","虹色","彩虹","彩虹","무지개") \
 X(Den1,"Rare boost","レア率アップ","稀有提升","稀有提升","희귀 증가") \
 X(Den2,"Strong boost","レア率大アップ","稀有大幅提升","稀有大幅提升","희귀 대폭 증가") \
 X(Den3,"Super-rare boost","超レア率アップ","超稀有提升","超稀有提升","초희귀 증가") \
 X(Den4,"All rare","すべてレア","全部稀有","全部稀有","모두 희귀") \
 X(Den5,"Best unlocked","解放済み最高","已解锁最佳","已解鎖最佳","해금된 최고") \
 X(Effect1,"Training","修練","修炼","修練","수련") \
 X(Effect2,"Gathering","採取","采集","採集","채집") \
 X(Effect3,"Finding","探索","探索","探索","탐색") \
 X(Effect4,"Lucky","幸運","幸运","幸運","행운") \
 X(Effect5,"Kinship","絆","羁绊","羈絆","유대") \
 X(Effect6,"Adamant","堅牢","坚固","堅固","견고") \
 X(Effect7,"Might","剛力","力量","力量","힘") \
 X(Effect8,"Recovery","回復","恢复","恢復","회복") \
 \
 X(ButtonResetAll,"Reset all","リセット","全部重置","全部重設","초기화") \
 X(ButtonOpen,"Open","開く","打开","開啟","열기") \
 X(ButtonLoad,"Load","読込","读取","讀取","불러오기") \
 X(ButtonSave,"Save","保存","保存","儲存","저장") \
 X(ButtonBack,"Back","戻る","返回","返回","돌아가기") \
 X(ButtonCreate,"Create","作成","创建","建立","만들기") \
 X(ButtonVerify,"Verify","検証","校验","驗證","검증") \
 X(ButtonArm,"Arm","準備","准备","準備","준비") \
 X(ButtonConfirm,"Confirm","確定","确认","確認","확인") \
 X(ButtonCancel,"Cancel","キャンセル","取消","取消","취소") \
 X(ButtonRefill,"Refill","補充","补满","補滿","보충") \
 X(ButtonGameLanguage,"Game language","ゲームと同じ","跟随游戏","跟隨遊戲","게임 언어") \
 X(ButtonEnglish,"English","English","English","English","English") \
 X(SlotFormat,"Slot %u%s","スロット%u%s","槽位%u%s","欄位%u%s","슬롯 %u%s") \
 X(SlotEmpty," (empty)","（空）","（空）","（空）"," (비어 있음)") \
 X(NoBackups,"No backups","バックアップなし","无备份","無備份","백업 없음") \
 \
 X(HelpKeys,"Q / E: category   |   Minus / Plus: adjust; middle: current value","Q / E：カテゴリー   |   マイナス／プラス：調整、中央：現在の値","Q / E：切换类别   |   减 / 加：调整；中间：当前值","Q / E：切換類別   |   減 / 加：調整；中間：目前數值","Q / E: 카테고리   |   마이너스 / 플러스: 조정, 가운데: 현재 값") \
 X(TableWaiting,"Waiting for the game tables.","ゲームのデータ読込を待っています。","正在等待游戏数据表。","正在等待遊戲資料表。","게임 테이블을 기다리는 중입니다.") \
 X(TableConflict,"Conflicting table values: this control has not been applied.","データの値が一致しないため、この設定は適用されていません。","数据表数值冲突：此设置未生效。","資料表數值衝突：此設定未生效。","테이블 값이 충돌하여 이 설정은 적용되지 않았습니다.") \
 X(StudioHelpRestoreLast,"Restore your saved options when the game starts. Off starts at Off / Normal; Studio stays available in Camp.","ゲーム起動時に保存した設定を復元します。オフにすると初期状態で開始します。Studioはキャンプから使えます。","游戏启动时恢复已保存的设置。关闭则以默认状态开始；仍可在营地使用Studio。","遊戲啟動時恢復已儲存的設定。關閉則以預設狀態開始；仍可在營地使用Studio。","게임 시작 시 저장된 설정을 복원합니다. 끄면 기본 상태로 시작하며, Studio는 캠프에서 계속 사용할 수 있습니다.") \
 X(StudioHelpProfiles,"Save or load five profiles. Your last-used settings are saved automatically.","5つのプロファイルに保存・読込できます。最後に使った設定は自動保存されます。","可保存或读取5个方案。最近使用的设置会自动保存。","可儲存或讀取5個方案。最近使用的設定會自動儲存。","프로필 5개를 저장하거나 불러옵니다. 마지막 설정은 자동 저장됩니다.") \
 X(StudioHelpBackups,"Browse verified save backups, create one, or queue a restore for after the game exits.","検証済みのバックアップを確認・作成したり、ゲーム終了後の復元を予約できます。","浏览已校验的存档备份、创建备份，或预约在游戏退出后恢复。","瀏覽已驗證的存檔備份、建立備份，或預約在遊戲結束後恢復。","검증된 세이브 백업을 확인·생성하거나, 게임 종료 후 복원을 예약합니다.") \
 X(StudioHelpSelectedProfile,"Choose one of five profile slots. Profiles contain the 29 existing gameplay controls.","5つのスロットから選びます。プロファイルには29項目のゲーム設定が含まれます。","从5个方案槽位中选择。方案包含29项游戏设置。","從5個方案欄位中選擇。方案包含29項遊戲設定。","프로필 슬롯 5개 중 하나를 고릅니다. 프로필에는 게임 설정 29개가 들어 있습니다.") \
 X(StudioHelpProfileActions,"Load the selected profile, save your current settings into it, or return.","選択中のプロファイルを読み込む、現在の設定を保存する、または戻ります。","读取所选方案、将当前设置保存到该方案，或返回。","讀取所選方案、將目前設定儲存到該方案，或返回。","선택한 프로필을 불러오거나, 현재 설정을 저장하거나, 돌아갑니다.") \
 X(StudioHelpNoBackups,"No save backups yet.","バックアップはまだありません。","尚无存档备份。","尚無存檔備份。","아직 세이브 백업이 없습니다.") \
 X(StudioHelpCreateBackup,"Copy and verify current save files. Wait for the game to finish saving first.","現在のセーブデータをコピーして検証します。ゲームの保存完了を待ってから実行してください。","复制并校验当前存档文件。请先等待游戏保存完成。","複製並驗證目前存檔檔案。請先等待遊戲儲存完成。","현재 세이브 파일을 복사하고 검증합니다. 게임 저장이 끝난 뒤 실행하세요.") \
 X(StudioHelpVerifyBackup,"Check every selected backup file against its recorded hash.","選択中のバックアップの全ファイルを記録済みハッシュと照合します。","将所选备份的每个文件与记录的哈希值比对。","將所選備份的每個檔案與記錄的雜湊值比對。","선택한 백업의 모든 파일을 기록된 해시와 대조합니다.") \
 X(StudioHelpRestoreBackup,"Arm, then Confirm: restore the selected backup only AFTER the game closes. Current saves get a safety backup. Cancel removes a queued restore.","「準備」→「確定」で、ゲーム終了後に選択中のバックアップを復元します。現在のセーブは安全のためバックアップされます。「キャンセル」で予約を解除します。","先“准备”再“确认”：仅在游戏关闭后恢复所选备份。当前存档会先做安全备份。“取消”可撤销已预约的恢复。","先「準備」再「確認」：僅在遊戲關閉後恢復所選備份。目前存檔會先做安全備份。「取消」可撤銷已預約的恢復。","'준비' 후 '확인': 게임이 종료된 뒤에만 선택한 백업을 복원합니다. 현재 세이브는 안전 백업됩니다. '취소'로 예약을 해제합니다.") \
 X(StudioHelpReturn,"Return to the Inventory controls.","所持品の設定に戻ります。","返回物品设置。","返回物品設定。","소지품 설정으로 돌아갑니다.") \
 X(StudioHelpReset,"Open confirmation to reset all 29 gameplay controls to Off / Normal. Choose No to cancel. Profiles and backups are kept.","29項目のゲーム設定をすべてオフ／通常に戻す確認画面を開きます。「いいえ」で中止。プロファイルとバックアップは残ります。","打开确认窗口，将29项游戏设置全部重置为关闭/正常。选择“否”可取消。方案与备份会保留。","開啟確認視窗，將29項遊戲設定全部重設為關閉／正常。選擇「否」可取消。方案與備份會保留。","29개 게임 설정을 모두 끄기/기본으로 되돌리는 확인 창을 엽니다. '아니요'로 취소합니다. 프로필과 백업은 유지됩니다.") \
 X(StudioHelpTools,"One-time actions: add Zenny, refill item stacks you already own, and choose Studio's text language.","1回限りの便利機能：ゼニー追加、所持アイテムの補充、Studioの表示言語。","一次性快捷操作：增加金钱、补满已有道具、选择Studio显示语言。","一次性快捷操作：增加金錢、補滿已有道具、選擇Studio顯示語言。","일회성 기능: 제니 추가, 보유 아이템 보충, Studio 표시 언어 선택.") \
 X(StudioHelpZenny,"Add Zenny to your wallet once (up to the 9,999,999 limit). Use outside battle with a save loaded.","所持ゼニーを1回追加します（上限9,999,999）。セーブデータ読込後、バトル外で使ってください。","向钱包一次性增加金钱（上限9,999,999）。需已读取存档且不在战斗中。","向錢包一次性增加金錢（上限9,999,999）。需已讀取存檔且不在戰鬥中。","지갑에 제니를 한 번 추가합니다(최대 9,999,999). 세이브를 불러온 뒤 전투 밖에서 사용하세요.") \
 X(StudioHelpRefillItems,"Top up every healing and support item you already own to its stack limit. Items you do not own are never added.","所持している回復・補助アイテムを上限まで補充します。持っていないアイテムは追加されません。","将已持有的回复与辅助道具补满至上限。不会添加未持有的道具。","將已持有的回復與輔助道具補滿至上限。不會添加未持有的道具。","보유 중인 회복·보조 아이템을 최대치까지 채웁니다. 없는 아이템은 추가되지 않습니다.") \
 X(StudioHelpRefillMaterials,"Top up every ordinary crafting material you already own to its stack limit. Items you do not own are never added.","所持している通常素材を上限まで補充します。持っていない素材は追加されません。","将已持有的普通素材补满至上限。不会添加未持有的素材。","將已持有的一般素材補滿至上限。不會添加未持有的素材。","보유 중인 일반 소재를 최대치까지 채웁니다. 없는 소재는 추가되지 않습니다.") \
 X(StudioHelpLanguage,"Game language: Studio follows the game's text language. English: always show Studio in English.","ゲームと同じ：ゲームの表示言語に合わせます。English：常に英語で表示します。","跟随游戏：Studio使用游戏的文字语言。English：始终显示英文。","跟隨遊戲：Studio使用遊戲的文字語言。English：始終顯示英文。","게임 언어: 게임의 텍스트 언어를 따릅니다. English: 항상 영어로 표시합니다.") \
 \
 X(NoticeAutosave,"Settings are saved automatically.","設定は自動で保存されます。","设置会自动保存。","設定會自動儲存。","설정은 자동으로 저장됩니다.") \
 X(NoticeSaveFailed,"Settings could not be saved. Check the native data folder.","設定を保存できませんでした。データフォルダーを確認してください。","无法保存设置。请检查数据文件夹。","無法儲存設定。請檢查資料夾。","설정을 저장하지 못했습니다. 데이터 폴더를 확인하세요.") \
 X(NoticeResetDone,"All 29 gameplay options reset to Off / Normal. Profiles and backups kept.","29項目のゲーム設定をすべてオフ／通常に戻しました。プロファイルとバックアップは残っています。","29项游戏设置已全部重置为关闭/正常。方案与备份已保留。","29項遊戲設定已全部重設為關閉／正常。方案與備份已保留。","29개 게임 설정을 모두 끄기/기본으로 되돌렸습니다. 프로필과 백업은 유지됩니다.") \
 X(NoticeAutoloadDisabled,"Saved settings are kept. Options start at Off / Normal.","保存した設定は残っています。各項目はオフ／通常で開始します。","已保存的设置仍保留。各选项以关闭/正常开始。","已儲存的設定仍保留。各選項以關閉／正常開始。","저장된 설정은 유지됩니다. 옵션은 끄기/기본으로 시작합니다.") \
 X(NoticeRecovered,"Recovered the previous valid settings file.","以前の有効な設定ファイルを復元しました。","已恢复上一个有效的设置文件。","已恢復上一個有效的設定檔。","이전의 유효한 설정 파일을 복구했습니다.") \
 X(NoticeNoSaved,"No valid saved settings were found. Current defaults are active.","有効な保存設定が見つかりません。初期設定を使用しています。","未找到有效的已保存设置。当前使用默认值。","未找到有效的已儲存設定。目前使用預設值。","유효한 저장 설정이 없습니다. 기본값을 사용합니다.") \
 X(NoticeWaitPrevious,"Please wait for the previous backup action.","前のバックアップ処理が終わるまでお待ちください。","请等待上一个备份操作完成。","請等待上一個備份操作完成。","이전 백업 작업이 끝날 때까지 기다려 주세요.") \
 X(NoticeNoBackupSelected,"There is no backup selected.","バックアップが選択されていません。","未选择备份。","未選擇備份。","선택된 백업이 없습니다.") \
 X(NoticeWorking,"Working... please wait.","処理中です…お待ちください。","处理中…请稍候。","處理中…請稍候。","처리 중입니다… 잠시 기다려 주세요.") \
 X(NoticeRequestFailed,"Could not send the backup request.","バックアップ要求を送信できませんでした。","无法发送备份请求。","無法傳送備份請求。","백업 요청을 보내지 못했습니다.") \
 X(NoticePreferenceFailed,"Startup preference could not be saved.","起動時の設定を保存できませんでした。","无法保存启动设置。","無法儲存啟動設定。","시작 설정을 저장하지 못했습니다.") \
 X(NoticeAutoloadOn,"Your saved options will be restored next time.","次回、保存した設定が復元されます。","下次启动时将恢复已保存的设置。","下次啟動時將恢復已儲存的設定。","다음 실행 시 저장된 설정이 복원됩니다.") \
 X(NoticeAutoloadOff,"Next launch starts at Off / Normal. Saved profiles are kept.","次回はオフ／通常で開始します。保存したプロファイルは残ります。","下次启动将以关闭/正常开始。已保存的方案会保留。","下次啟動將以關閉／正常開始。已儲存的方案會保留。","다음 실행은 끄기/기본으로 시작합니다. 저장된 프로필은 유지됩니다.") \
 X(NoticeProfileSaved,"Profile saved.","プロファイルを保存しました。","方案已保存。","方案已儲存。","프로필을 저장했습니다.") \
 X(NoticeProfileSaveFailed,"Profile could not be saved.","プロファイルを保存できませんでした。","无法保存方案。","無法儲存方案。","프로필을 저장하지 못했습니다.") \
 X(NoticeProfileEmpty,"Profile is empty or failed verification. Current settings kept.","プロファイルが空か、検証に失敗しました。現在の設定のままです。","方案为空或校验失败。当前设置保持不变。","方案為空或驗證失敗。目前設定保持不變。","프로필이 비어 있거나 검증에 실패했습니다. 현재 설정을 유지합니다.") \
 X(NoticeProfileLoaded,"Profile loaded and saved as your current settings.","プロファイルを読み込み、現在の設定として保存しました。","已读取方案并保存为当前设置。","已讀取方案並儲存為目前設定。","프로필을 불러와 현재 설정으로 저장했습니다.") \
 X(NoticeCreateBackupFirst,"Create a backup first.","先にバックアップを作成してください。","请先创建备份。","請先建立備份。","먼저 백업을 만드세요.") \
 X(NoticeArmed,"Armed for 15 seconds. Confirm to restore this backup AFTER exiting the game.","15秒間有効です。「確定」でゲーム終了後にこのバックアップを復元します。","已准备15秒。选择“确认”将在退出游戏后恢复此备份。","已準備15秒。選擇「確認」將在結束遊戲後恢復此備份。","15초 동안 준비됩니다. '확인'을 누르면 게임 종료 후 이 백업을 복원합니다.") \
 X(NoticeArmFirst,"Select Arm first, then Confirm within 15 seconds.","先に「準備」を選び、15秒以内に「確定」してください。","请先选择“准备”，再在15秒内“确认”。","請先選擇「準備」，再於15秒內「確認」。","먼저 '준비'를 누른 뒤 15초 안에 '확인'하세요.") \
 X(NoticeZennyAdded,"Added %d Zenny. Wallet: %d.","%dゼニーを追加しました。所持金：%d","已增加%d金钱。当前：%d","已增加%d金錢。目前：%d","%d 제니를 추가했습니다. 보유: %d") \
 X(NoticeZennyFull,"Your wallet is already at the 9,999,999 limit.","所持金はすでに上限（9,999,999）です。","金钱已达上限9,999,999。","金錢已達上限9,999,999。","이미 최대치(9,999,999)입니다.") \
 X(NoticeNeedSave,"Load a save and leave battle first.","セーブデータを読み込み、バトル外で使ってください。","请先读取存档并离开战斗。","請先讀取存檔並離開戰鬥。","세이브를 불러오고 전투 밖에서 사용하세요.") \
 X(NoticeRefilled,"Refilled %u owned item stacks.","所持アイテム%u種類を補充しました。","已补满%u种已有道具。","已補滿%u種已有道具。","보유 아이템 %u종을 보충했습니다.") \
 X(NoticeNothingToRefill,"Every owned stack is already full.","補充が必要なアイテムはありません。","所有已有道具均已满。","所有已有道具均已滿。","보충할 아이템이 없습니다.") \
 X(NoticeFollowGame,"Studio text now follows the game language.","Studioの表示をゲームの言語に合わせました。","Studio文字现已跟随游戏语言。","Studio文字現已跟隨遊戲語言。","이제 Studio가 게임 언어를 따릅니다.") \
 X(NoticeEnglish,"Studio text is now English.","Studio text is now English.","Studio text is now English.","Studio text is now English.","Studio text is now English.")

enum Id:unsigned{
#define KS_ID(id,en,ja,hans,hant,ko) id,
 KS_TEXT(KS_ID)
#undef KS_ID
 Count
};
inline constexpr const char* table[Count][Languages]{
#define KS_ROW(id,en,ja,hans,hant,ko) {en,ja,hans,hant,ko},
 KS_TEXT(KS_ROW)
#undef KS_ROW
};

// The game's text language, chosen from the verified menu block; and the user's override.
inline unsigned game=En;
inline bool englishOnly=false;
inline unsigned active(){return englishOnly||game>=Languages?En:game;}
inline const char* text(unsigned id){
 if(id>=Count)return "";
 auto value=table[id][active()];
 return value&&*value?value:table[id][En];
}
inline unsigned fromUi(const char* ui){
 for(unsigned l=0;l<Languages;++l)if(ui&&!strcmp(ui,languageCodes[l]))return l;
 return En;
}
// Drop an incomplete UTF-8 sequence left at the end by truncation, so the game never
// receives malformed text from a fixed-size buffer.
inline void utf8Fit(char* s){
 size_t n=strlen(s),i=n,continuation=0;
 while(i>0&&continuation<3&&(static_cast<unsigned char>(s[i-1])&0xC0)==0x80){--i;++continuation;}
 if(i==0)return;
 auto lead=static_cast<unsigned char>(s[i-1]);
 size_t need=lead<0x80?1:(lead&0xE0)==0xC0?2:(lead&0xF0)==0xE0?3:(lead&0xF8)==0xF0?4:0;
 if(need==0||continuation+1<need)s[i-1]=0;
}
inline void format(char* out,size_t size,const char* pattern,...){
 if(!size)return;va_list args;va_start(args,pattern);vsnprintf(out,size,pattern,args);va_end(args);out[size-1]=0;utf8Fit(out);
}
inline void copy(char* out,size_t size,const char* value){format(out,size,"%s",value?value:"");}
}
