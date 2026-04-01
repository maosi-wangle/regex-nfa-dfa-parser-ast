## 🖥 编译环境

- **操作系统**：Windows 10/11 (64位)
- **Qt 版本**：Qt 5.14.2
- **编译器**：MinGW 7.3.0+ (64-bit) 或 MSVC 2017/2019+
- **构建工具**：qmake

## 🚀 编译与运行

1. 使用 Qt Creator 打开项目根目录 `DFAnormal.pro`
2. 选择构建套件：`Desktop Qt 5.14.2 MinGW 64bit`
3. 构建项目：按 `Ctrl+B` 或点击 Build 按钮
4. 运行程序：按 `Ctrl+R` 或点击 Run 按钮
5. 生成可执行文件后，也可以直接双击 `DFAnormal.exe` 启动

## 📂 项目结构

```text
项目根目录 /
├── DFAnormal.pro        # qmake 项目配置文件
├── main.cpp             # 程序入口
├── mainwindow.h/.cpp    # 主界面逻辑
├── nfa.h/.cpp           # NFA 构造模块
├── dfa.h/.cpp           # DFA 构造与最小化
├── lexergenerator.* # 词法分析器代码生成
├── grammar.h/.cpp       # 文法解析模块
├── lr0.h/.cpp           # LR (0) 分析模块
├── slr1.h/.cpp          # SLR (1) 分析模块
├── module_p1.h/.cpp     # LR (1) 分析模块
├── parser.h/.cpp        # 语法分析驱动
├── syntaxtree.h/.cpp    # 语法树生成与可视化
└── test/                # 测试用例目录
```

## 📌 使用说明

1. **词法分析**：输入正规式 → 构建自动机 → 查看 NFA/DFA → 生成词法分析器代码
2. **语法分析**：输入 BNF 文法 → 计算 First/Follow → 生成 LR 分析表 → 检测冲突
3. **编译演示**：输入源代码 → 执行语法分析 → 查看单步过程 → 可视化语法树