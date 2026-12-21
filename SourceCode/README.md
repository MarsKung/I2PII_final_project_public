# 餘燼守望者

I2P II Final Project。組員：林湘貿、龔振宇

## 編譯和執行

在專案根目錄用 PowerShell 或 cmd：

```
MinGW\bin\make.exe -C SourceCode debug
cd SourceCode
.\game.exe
```

`make` 會同時編譯 8 個檔案。VS Code 可以直接執行 `Run game` 這個 task。遊戲會用相對路徑讀 `assets/`，所以要在 `SourceCode` 裡執行。

## 操作

| 按鍵 | 功能 |
|---|---|
| WASD | 移動 |
| 滑鼠左鍵 | 朝游標射火焰彈，按住會連續射（村莊裡不能攻擊） |
| 滑鼠右鍵 | 往移動方向衝刺，要按著 WASD |
| 1、2、3 | 在主角的位置放弓箭塔、火砲塔、毒霧塔（消耗能量，最多三座，村莊裡不能放） |
| Q | 喝小紅藥水 |
| E | 說話、開寶箱、進傳送門 |
| P 或 Esc | 暫停 |

開始前要先切換成英文輸入法，中文輸入法會讓 WASD 沒反應。

## Demo 用的功能

| 按鍵 | 功能 |
|---|---|
| F1 或 7 | 無敵，再按一次關掉 |
| F2 或 8 | 3 倍速，再按一次關掉 |
| F3 或 9 | 跳到下一關 |
| F4 或 0 | 加 500 金幣（只有在村莊可以用） |
| F5 或 6 | 戰鬥區的剩餘時間直接變成 10 秒 |

筆電的 F1～F5 如果被當成音量或鍵盤燈的快捷鍵，就用數字鍵。

## 流程

村莊 -> 灰燼森林 -> 村莊 -> 熔岩洞窟 -> 村莊 -> 魔王房 -> 結局。順序寫在 `Game::create_scene`。

## 資料夾

| 位置 | 內容 |
|---|---|
| `Game` | 主迴圈、狀態切換（選單、開場劇情、遊戲中、暫停、過關、失敗、勝利）和關卡順序 |
| `scenes/` | `Scene` -> `VillageScene`、`BattleScene` -> `BossScene`，`TileMap` 地圖，`StageConfig` 讀設定檔 |
| `characters/` | `Character` -> `Hero`、`Enemy` -> `Wolf`、`Hunter`、`Slime`、`Mimic`、`BossHeart` |
| `objects/` | `Interactable` -> `NPC`、`Chest`、`Portal`，可以按 E 互動的東西 |
| `turrets/` | `Turret` -> `ArrowTurret`、`CannonTurret`、`PoisonTurret` |
| `combat/` | `Projectile` 會飛的東西，`Pickup` 掉在地上的東西 |
| `systems/` | `Pathfinder` BFS 找路、`Camera` 鏡頭、`UpgradeCard` 升級卡片、`Shop` 商店、`Equipment` 裝備、`Quest` 村長的任務 |
| `ui/` | `UIElement` -> `Button`、`Bar`、`Hotbar`、`Hud`、`CardPicker`、`DialogBox`、`ShopPanel`、`QuestTracker`、`MiniMap` |
| `data/` | `DataCenter` 輸入狀態、`FontCenter` 字型、`AudioCenter` 音樂和音效 |
| `assets/stage/` | 每個場景的設定：名稱、地圖、顏色、會出現哪些敵人、`time` 要撐幾秒（沒寫就是沒有時間限制）、`mimic` 幾隻寶箱怪 |
| `assets/map/` | 地圖，每個符號的意思寫在 `TileMap.h` |
| `assets/dialog/` | NPC 的台詞，一行一句 |

`shapes/`、`Object.h`、`Utils.h` 和 `data/ImageCenter` 是課程提供的；`Main.cpp`、`DataCenter`、`FontCenter`、`makefile` 是照課程的寫法改的。聲音用的是自己寫的 AudioCenter。

數值（血量、速度、傷害、價格）大多寫在各個 .cpp 最上面的 `XxxSetting`。卡片的效果在 `UpgradeCard.h`，裝備的效果在 `Equipment.cpp`。

## 素材來源

- 圖片：使用 Google Gemini 生成，原圖在專案根目錄的 `art_raw/`
- 音樂：Wikimedia Commons 上公眾領域的管弦樂錄音，詳細資料在專案根目錄的 `CREDITS.md`
- 音效：`art_tools/make_sfx.py` 用程式合成（方波和雜訊）
- 字型：Noto Sans TC（SIL Open Font License 1.1），授權在 `assets/font/NotoSansTC-LICENSE.txt`

要重新產生圖片：在專案根目錄執行 `python art_tools/build_assets.py`（需要 Pillow）。
它會把 `art_raw/` 的原圖切開、去掉洋紅色背景、縮成遊戲用的大小，存到 `assets/image/`。
音樂是用 ffmpeg 從 Commons 的錄音截出片段、統一響度，轉成 ogg 放在 `assets/music/`（`art_raw/audio/` 是舊版的 AI 音樂，已經不用了）。

## 還沒做

- 逐格的角色動畫（現在是用程式做的：走路跳動、受傷變色、衝刺殘影、倒下躺平）
