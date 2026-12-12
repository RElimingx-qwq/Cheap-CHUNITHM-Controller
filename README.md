# Cheap-CHUNITHM-Controller
本教程不提供软件，请自行搜索。

## Pt.St
**接线请断电，Pico 连线仅可以 3.3v 不然 MPR 会烧**

本教程提供的是 8 键版控制器，当然，可以通过多个 MPR 模块扩展，文档不多赘述。

请下载 Arduino IDE [link](https://www.arduino.cc/)。

安装 RP2024 环境：文件/ 首选项 / 附加开发板管理器网址，输入 https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json

保存后，点击开发板管理器，搜索 pico，下载 `Raspberry Pi Pico/RP2040/RP2350`。

然后，去库管理器，搜索 Adafruit MPR121，全部安装。

## Pt.1 / 前提
- 必需品
  - RP2040 Pico 开发板
  - Pico USB 数据线
  - MPR121 触摸模块
  - 导电铝箔胶带
  - 红外传感器
  - 公对公 / 公对母 / 母对母杜邦线若干
  - 面包板
- 非必需品
  - 鳄鱼夹线


大约 $80$ 元左右就能买完。
## Pt.2 / 硬件测试
### Pt.2.1 Pico 测试
接上 USB 线，按住 BOOTEST 观察电脑是否有 U 盘插入。
## Pt.2.2 MPR121 测试
断电接线：
```
Pico MPR
3v3  VCC/3v3
GND  GND
GP4  SDA
GP5  SCL
```
在 Arduino IDE 中，文件 / 示例 / `Adafruit MPR121` / `MPR121test`

点击上传进入编译，打开：工具 / 串口监视器，触摸 `E0` 等引脚观察是否有 `0 touched` 等输出。

上传 `MPRTEST.ino` 中的代码。

### Pt.2.3 红外模块
最好接 $4$ 个红外。

接线表
```cpp
OUT 分别接到 GP10 ~ GP13
VCC 3v3
GND GND
```
如果不够，请用面包板引出。

接好后，观察挥手能否让它的灯亮起。

如果可以，则上传以下代码。
## Pt.AT 手工制作
将引脚用杜邦线引出，使用鳄鱼夹夹上杜邦线的另一端（公头），鳄鱼线另一端夹在铜箔上，测试是否能：触摸铜箔 -> 输出。

如果没有购买鳄鱼夹线，可以把公头粘在铜箔上。

如果有更好的方案也可以自制，原理：
>MPR 引脚引出 $\to$ 铜箔触摸
## Pt.3 / 上传 & 导入
### Pt.3.1 触摸模块
上传 `MPR.ino` 中的代码。
测试是否能以键盘形式打字。
### Pt.3.2 红外模块

上传 `all.ino` 中的代码。
end.
## Pt.4 FAQ
>`'s', 'd', 'f', 'g', 'h', 'j', 'k', 'l'` 都是什么意思。
>
>游戏文件中 `segatools.ini` 的按键映射，可自行修改。

>主播主播为什么要 $4$ 个红外。
>
>防止抬手不灵敏，可以左 $2$ 右 $2$，想再多可以咨询 AI。
