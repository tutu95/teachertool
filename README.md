# teachertool

The App is a simple project. It has several features: it can sort students' scores (and even their average scores), sort the school or grade's ascent and display score trends, show high and low scores rising and falling, add a student's school, class, and name as input, output the data, and remember scores. It can also display various trend charts and use virtual scores for comparison. The crawling feature is able to acquire a section of countable scores to match the corresponding school. The feature can use crawled photos, and an HTML page can be created. It uses QQ (a Chinese software) to arrange homework and exam scores and post them to students' parents' phones. The photo uses a little AI skill (not DeepSeek, if that applies). The data source of the App is all text.

不是很优秀的代码 帮助老师了解学生成绩和分数发送
# ScoreAssistant（查分助手）

一个基于 Qt 的桌面端成绩管理小工具，面向班主任/任课老师，
用于录入学生名单与考试成绩、查看班级/年级排名、生成成绩趋势图与分数分布图。

> 个人学习项目。功能以"跑通流程"为主，代码结构和健壮性还有很大改进空间，
> 欢迎提 issue 指正，但请勿用于生产环境的正式教务管理。

## 功能

- 树形结构管理学校 → 年届 → 班级 → 学生
- 录入/修改学生各科成绩（语文、数学、英语、理综/文综、总分、文理科、考试日期）
- 班级排名、年级排名
- 学生成绩趋势折线图（点击表头科目触发）
- 班级总分分布饼图，点击扇区可筛选对应分数段的学生
- 单行 / 多行导入名单与成绩（TXT）
- 撤销操作（revokelog.xml 记录）
- 发送成绩给家长（接口预留，具体实现见源码）

## 技术栈

- C++ / Qt 5（Qt Widgets + Qt Charts）
- qmake 构建
- 数据以纯文本（空格分隔）存储于程序目录下

## 如何运行

代码不在master


1. 安装 Qt 5（含 Qt Charts 模块）和对应编译器
2. 用 Qt Creator 打开 `scoreassistant.pro`（或 CMakeLists.txt）
3. 构建并运行
4. 首次运行建议先点菜单"重建资料"生成示例数据，再在树中操作

> 仅在 Windows + Qt 5.x 上验证过，其他平台未测试。

## 数据文件说明

程序运行时会在可执行文件目录下读写以下文件：

- `1.txt`：学校/年届/班级/学生名单
- `a.txt`：学生成绩明细
- `revokelog.xml`：撤销日志
- `backup-*.bak`：重建资料时的自动备份

格式为空格分隔的纯文本，**学生姓名中不要包含空格**。

## 已知局限

- **数据存储**：纯文本 + 字符串匹配定位，文件名和顺序变动容易出错，不适合并发或大批量数据
- **健壮性**：部分函数错误处理较简单，边界情况（空名单、格式错误行）主要靠弹窗提示
- **代码组织**：主要逻辑集中在 `mainwindow.cpp`，尚未拆分模块，缺少单元测试
- **编码**：部分读写使用 GBK，跨平台可能有乱码
- **构建**：仅验证过 Windows + Qt 5，Linux/macOS 未测试
- **网络功能**：相关头文件已引入，"发送成绩给家长"部分实现尚验证, 爬取本科院校近年达线分功能未验证。


## 许可

个人学习项目 如要引用随便用 **粗体** 


Some folks are born for the Great Wall.
有些人为长城而生
The Wall is ten million meters long.
这墙有10000000米
When the Great collapsed, a hole showed.
当伟大崩溃时，一个洞出现了
Lord, my blood and flesh become bricks.
主啊我的血肉就成为了砖块
I'm a man, I'm a human.
我是人，我是人类
My body isn't a consumable.
我的身体不是消耗品
I'm a man, I'm a human.
我是人，我是人类
My destiny shouldn't be a fable.
我的命运不该是寓言
Some folks are born to own a wealth of egg.
有些人生来就拥有大量的鸡蛋
Hoo, was the fried rice a great grace?
呼，炒饭是伟大的恩赐？
When the rice and pickles become a couple.
当这饭和泡菜凑成一对
Lord, Does “the master of future” eat so cheap?
主啊，未来的主人吃的如此寒酸？
I'm a human, I'm a Sichuanese.
我是人，我是四川人
What does Sichuan cuisine taste like?
川菜到底是什么滋味？
I'm a man, I'm a human
我是人，我是人类.
The egg fried rice that I did enough.
蛋炒饭我吃够了
Some folks are Han and descent on the land.
有些人是汉族出生在这儿
The duty thrown to you building wow.
建设的责任和义务就丢给你
We had thought that we enjoyed benefits too.
我们还想着我们享有的利益.
Lord, the contract isn't balance absolutely.
主啊，这份契约绝对不公平
I'm a man, I'm a human.
我是人，我是人类
I'm not willing to be borne heavy.
我不愿意担这重量
I'm a man, I'm a human. 
我是人，我是人类
In the world labores of Han more more more.
在这世界上的汉族劳力会更多更多更多

