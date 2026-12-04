# 無人機飛行實作 - 期末專題開發環境建置指南 (Windows)

這份文件將引導大家在 Windows 上建立開發環境。我們**直接在 Windows 上編譯與燒錄**。

所有人使用相同版本的工具，編譯器為 **GNU Arm Embedded Toolchain 9-2019-q4-major**，確保大家的編譯結果一致。

> 📌 **流程總覽**
>
> 1. 安裝 VS Code 與 Git
> 2. 下載三個工具，放到 `C:\drone_tools\`
> 3. 設定環境變數 PATH（只需做一次）
> 4. 安裝 VS Code 擴充套件（C/C++、Serial Monitor）
> 5. 下載專題程式碼
> 6. 編譯與燒錄
> 7. 用 Serial Monitor 查看數據

---

## 📋 第一部分：安裝基礎軟體

1. **Visual Studio Code (VS Code)**
   * [下載連結](https://code.visualstudio.com/)
2. **Git**
   * [下載連結](https://git-scm.com/download/win)
   * 安裝過程中一路按 Next 即可

> 📌 **指令要在哪裡輸入？**
>
> 本文件中每個指令區塊都可以在以下地方輸入：
>
> * **🖥️ PowerShell（系統管理員）**：以系統管理員身分開啟的 PowerShell 視窗
> * **🖥️ VS Code 終端機（PowerShell）**：VS Code 內建的終端機，按 `` Ctrl+Shift+` `` 開啟即可，不需系統管理員
>
> **如何以系統管理員身分開啟 PowerShell：**
>
> 1. 按 `Win` 鍵，搜尋 **PowerShell**。
> 2. 在 **Windows PowerShell** 上按右鍵，選擇 **「以系統管理員身分執行」**。
> 3. 跳出「是否允許此應用程式變更你的裝置」時，按 **「是」**。
>
> 開啟後，視窗標題會顯示 **「系統管理員: Windows PowerShell」**。

---

## 🧰 第二部分：下載工具並放到 `C:\drone_tools\`

### 1. 下載三個工具

點下面的連結就會直接開始下載：

| 工具 | 用途 | 下載連結 |
|---|---|---|
| ARM GCC 9-2019-q4-major | 編譯器 | [gcc-arm-none-eabi-9-2019-q4-major-win32.zip](https://developer.arm.com/-/media/Files/downloads/gnu-rm/9-2019q4/gcc-arm-none-eabi-9-2019-q4-major-win32.zip) |
| xPack Windows Build Tools 4.4.1-3 | 提供 `make` | [xpack-windows-build-tools-4.4.1-3-win32-x64.zip](https://github.com/xpack-dev-tools/windows-build-tools-xpack/releases/download/v4.4.1-3/xpack-windows-build-tools-4.4.1-3-win32-x64.zip) |
| stlink 1.7.0 | 燒錄工具 `st-flash` | [stlink-1.7.0-x86_64-w64-mingw32.zip](https://github.com/stlink-org/stlink/releases/download/v1.7.0/stlink-1.7.0-x86_64-w64-mingw32.zip) |

* *若 ARM GCC 的連結打不開，請到 [Arm 官方下載頁](https://developer.arm.com/downloads/-/gnu-rm/9-2019-q4-major) 點選 `gcc-arm-none-eabi-9-2019-q4-major-win32.zip`。*
* *stlink 請使用 **1.7.0**，不要使用 1.8.0（1.8.0 的 Windows 版會缺少 `libusb-1.0.dll`）。*

> ⚠️ **下載後若 Windows 擋下執行檔**：請先在 zip 檔上按右鍵 →「內容」→ 勾選「**解除封鎖**」→ 確定，再進行解壓縮。

### 2. 解壓縮並整理資料夾

1. 在 `C:\` 底下建立資料夾 **`drone_tools`**。
2. 在 `C:\drone_tools\` 裡建立三個資料夾：**`gcc`**、**`make`**、**`stlink`**。
3. 將三個 zip 分別解壓縮到對應的資料夾。
4. **把多出來的一層資料夾去掉**：有些 zip 解開後外面會多一層資料夾，例如 `make\xpack-windows-build-tools-4.4.1-3\bin\`。請打開這層資料夾，把裡面所有東西剪下，貼到上一層，再刪掉空的資料夾。

完成後的結構必須是這樣（每個資料夾底下都直接是 `bin`）：

```text
C:\drone_tools\
├── gcc\
│   └── bin\arm-none-eabi-gcc.exe
├── make\
│   └── bin\make.exe
└── stlink\
    └── bin\st-flash.exe
```

以 `gcc\` 為例，打開 `C:\drone_tools\gcc\` 後，應該直接看到 `arm-none-eabi`、`bin`、`lib`、`share` 這幾個資料夾，中間不能再多一層：

![gcc_folder](docs/images/gcc_folder.png)

### 3. 檢查位置是否正確

**🖥️ PowerShell（系統管理員）**

```powershell
Test-Path C:\drone_tools\gcc\bin\arm-none-eabi-gcc.exe, C:\drone_tools\make\bin\make.exe, C:\drone_tools\stlink\bin\st-flash.exe
```

![test_path](docs/images/test_path.png)

三行都顯示 `True` 才算完成。顯示 `False` 的那個，請回到上一步檢查是否多了一層資料夾。

---

## ⚙️ 第三部分：設定環境變數 PATH（只需做一次）

讓電腦知道去哪裡找這三個工具。貼上以下整段並按 Enter：

**🖥️ PowerShell（系統管理員）**

```powershell
$add = "C:\drone_tools\gcc\bin;C:\drone_tools\make\bin;C:\drone_tools\stlink\bin"
$p = [Environment]::GetEnvironmentVariable("Path", "User")
if ($p -notlike "*drone_tools*") { [Environment]::SetEnvironmentVariable("Path", "$p;$add", "User") }
```

> ⚠️ **設定完後，請關閉所有 PowerShell 與 VS Code 視窗再重新開啟**，新的設定才會生效。

重新開啟後，輸入以下指令確認：

**🖥️ PowerShell（系統管理員）**

```powershell
arm-none-eabi-gcc --version
make --version
st-flash --version
```

應該會看到：

```text
arm-none-eabi-gcc.exe (GNU Tools for Arm Embedded Processors 9-2019-q4-major) 9.2.1 20191025 (release) ...
GNU Make 4.4.1
Built for x86_64-w64-mingw32
...
v1.7.0
```

![version_check](docs/images/version_check.png)

---

## 🧩 第四部分：安裝 VS Code 擴充套件

開啟 VS Code，按 `Ctrl+Shift+X` 打開擴充套件面板，搜尋並安裝以下兩個擴充套件：

| 擴充套件 | 發行者 | 用途 |
|---|---|---|
| **C/C++ Extension Pack** | Microsoft | 程式碼提示、跳轉 |
| **Serial Monitor** | Microsoft | 查看 UART 數據（取代 screen） |

### 1. C/C++ Extension Pack

在搜尋欄輸入 `c++`，選擇發行者為 **Microsoft** 的 **C/C++ Extension Pack**，按 **Install**。

![cpp_extension](docs/images/cpp_extension.png)

### 2. Serial Monitor

在搜尋欄輸入 `serial monitor`，選擇發行者為 **Microsoft** 的 **Serial Monitor**（ID：`ms-vscode.vscode-serial-monitor`），按 **Install**。

* *搜尋結果中有很多名稱相似的擴充套件，請認明發行者為 **Microsoft**。[擴充套件頁面](https://marketplace.visualstudio.com/items?itemName=ms-vscode.vscode-serial-monitor)*

安裝完成後，VS Code 下方面板會多出 **SERIAL MONITOR** 分頁（使用方式請見第七部分）：

![serial_monitor_extension](docs/images/serial_monitor_extension.png)

---

## 📥 第五部分：下載專題程式碼

> ⚠️ **專案路徑請避免中文、空格，也不要放在 OneDrive 同步的資料夾**（例如「桌面」、「文件」），以免發生奇怪的錯誤。建議直接放在 `C:\` 底下。

### 1. 下載程式碼

**🖥️ PowerShell（系統管理員）**

```powershell
cd C:\
git clone https://github.com/IJhuang929/drone_final_project.git
```

![git_clone](docs/images/git_clone.png)

### 2. 用 VS Code 開啟專案

1. 開啟 VS Code，點選「檔案」→「開啟資料夾」→ 選擇 **`C:\drone_final_project`**。
2. 按 `` Ctrl+Shift+` `` 開啟 VS Code 終端機，第六部分的指令都在這個終端機中輸入。

---

## 💻 第六部分：編譯與燒錄（以 part1 為例）

### 1. 編譯

**🖥️ VS Code 終端機（PowerShell）**

```powershell
cd part1
make
```

最後一行出現以下文字，代表編譯成功，資料夾中會產生 `stm32_bin_image.bin`：

```text
arm-none-eabi-objcopy -O binary stm32_executable.elf stm32_bin_image.bin
```

![compile](docs/images/compile.png)

若要清除編譯產生的檔案、重新編譯：

**🖥️ VS Code 終端機（PowerShell）**

```powershell
make clean
make
```

### 2. 燒錄

將 **ST-Link**（燒錄器）插上電腦並接好板子，先確認電腦有偵測到 ST-Link：

**🖥️ VS Code 終端機（PowerShell）**

```powershell
st-info --probe
```

若有列出 ST-Link 的序號與晶片資訊（例如 `chipid: 0x0413`），代表連線正常。接著燒錄：

**🖥️ VS Code 終端機（PowerShell）**

```powershell
make flash
```

燒錄時板子的 LED 會閃爍，完成後會顯示 `Flash written and verified!` 之類的訊息。

> ⚠️ **若出現 `Couldn't find any ST-Link devices`**：請開啟「裝置管理員」，檢查 ST-Link 是否有黃色驚嘆號。若有，請安裝 ST 官方驅動 [STSW-LINK009](https://www.st.com/en/development-tools/stsw-link009.html)（下載需填寫 email），安裝後拔掉重插再試一次。

---

## 📟 第七部分：使用 Serial Monitor 查看數據

### 1. 找出 USB-TTL 的 COM 埠

將 **USB-TTL**（UART）插上電腦，開啟「裝置管理員」→「連接埠 (COM 和 LPT)」，找到類似 `USB-SERIAL CH340 (COM11)` 或 `CP210x (COM5)` 的裝置，記下 **COM 編號**。

* *不確定是哪一個時，可以把 USB-TTL 拔掉再插回，看哪一個消失又出現。*

### 2. 開啟 Serial Monitor

1. 在 VS Code 下方面板（與「終端機」同一排）點選 **SERIAL MONITOR** 分頁。
   * *若沒看到，按 `Ctrl+Shift+P`，輸入 `serial`，選擇 **Serial Monitor: Focus on Serial Monitor View**。*
2. 設定以下欄位：

| 欄位 | 設定 |
|---|---|
| Monitor Mode | Serial |
| Port | 你的 USB-TTL，例如 `COM11` |
| Baud rate | `115200` |

3. 按 **Start Monitoring** 開始接收數據，要停止時按 **Stop Monitoring**。

正常的話會看到類似這樣的數據：

![serial_output](docs/images/serial_output.png)

* *燒錄（ST-Link）與 Serial Monitor（USB-TTL）使用不同的 USB 裝置，可以同時進行，不需要先停止監看。*
* *若要查看原始位元組（例如檢查封包的 header 與 checksum），可以將顯示模式從 **Text** 切換為 **Hex**。*

---

## ❓ 常見問題

| 狀況 | 解決方式 |
|---|---|
| `make` 不是內部或外部命令 | PATH 沒有生效：確認第三部分已完成，並**關閉所有 VS Code 視窗後重新開啟** |
| 缺少 `libusb-1.0.dll` | 下載到 stlink 1.8.0，請改用 1.7.0 |
| `Couldn't find any ST-Link devices` | 安裝 ST-Link 驅動（STSW-LINK009），或換一條 USB 線、換一個 USB 孔 |
| Serial Monitor 的 Port 清單中沒有 USB-TTL | 檢查裝置管理員中 CH340 / CP210x 是否有黃色驚嘆號，若有請安裝對應驅動 |
| Serial Monitor 顯示 `Access denied` 或無法開啟 | 同一個 COM 埠同時只能被一個程式使用，請關閉 PuTTY、Arduino IDE 或其他 VS Code 視窗 |
| Serial Monitor 顯示亂碼 | Baud rate 與程式中 UART 的設定不一致，請確認為 `115200` |
| Git 顯示 `detected dubious ownership in repository` | 執行下方指令 A |
| 曾經使用 Docker + usbipd，現在 Windows 抓不到裝置 | 執行下方指令 B，再將裝置拔掉重插 |

**指令 A：🖥️ PowerShell（系統管理員）**

```powershell
git config --global --add safe.directory C:/drone_final_project
```

**指令 B：🖥️ PowerShell（系統管理員）**

```powershell
usbipd detach --all
usbipd unbind --all
```

---
