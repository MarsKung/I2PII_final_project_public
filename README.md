# 餘燼守望者

I2P II Final Project
組員：114000223 林湘貿、115000213 龔振宇

## 把專案跑起來

### 第一次 clone 下來

repo 沒有放課程模板附的 `MinGW/` 和 `allegro/`（將近 600 MB）。從課程模板把這兩個資料夾複製到專案根目錄，變成這樣：

```
I2PII_final_project_public/
├── MinGW/          ← 從模板複製
├── allegro/        ← 從模板複製
├── SourceCode/
└── README.md
```

### 編譯和執行

在專案根目錄用 PowerShell 或 cmd：

```
MinGW\bin\make.exe -C SourceCode debug
cd SourceCode
.\game.exe
```

- VS Code 可以按 Ctrl+Shift+B 編譯，或執行 `Run game` 這個 task。
- `make` 會同時編譯 8 個 .cpp，大約 10 到 15 秒。
- makefile 會用專案旁邊 `MinGW/` 裡的 g++。電腦上另外裝了 MSYS2 之類的 g++ 也不會用錯（以前會出現 `cannot execute 'cc1plus'`）。
- 遊戲開著的時候不能編譯：`game.exe` 被鎖住，會出現 Permission denied。
- 遊戲用相對路徑讀 `assets/`，所以要在 `SourceCode` 裡面執行。
- 玩之前先切成英文輸入法，中文輸入法會讓 WASD 沒反應。
