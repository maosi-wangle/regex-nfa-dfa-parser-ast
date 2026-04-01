/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：mainwindow.cpp
 * 标识符：SCNU_CS_QLW_MAINWINDOW_CPP_001
 * 摘要/模块功能说明：主窗口实现，集成词法/语法处理与界面交互
 *
 * (3) 当前版本与作者信息
 * 当前版本号：V1.0.0
 * 作者/修改者：戚林伟
 * 完成日期：2025-12-10
 *
 * (4) 版本历史信息
 * V1.0.0 【2025-12-10】 戚林伟 - 初始版本，完成模块核心功能开发
 **********************************************************************/

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QHeaderView>
#include <QRegularExpression>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QTableWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , nfaBuilder(new NFABuilder())
    , dfaBuilder(new DFABuilder())
    , lexerGenerator(new LexerGenerator())
    , grammar(new Grammar())
    , firstFollowCalc(nullptr)
    , lr0Builder(nullptr)
    , slr1Analyzer(nullptr)
    , lr1Builder(nullptr)
    , lr1Parser(nullptr)
    , treeBuilder(nullptr)
    , syntaxTree(nullptr)
    , astTree(nullptr)
{
    ui->setupUi(this);
    
    // 连接第一部分的信号槽
    connect(ui->buildNFAButton, &QPushButton::clicked, this, &MainWindow::onBuildNFA);
    connect(ui->loadTinyButton, &QPushButton::clicked, this, &MainWindow::onLoadTinyRules);
    connect(ui->clearButton, &QPushButton::clicked, this, &MainWindow::onClear);
    connect(ui->openFileButton, &QPushButton::clicked, this, &MainWindow::onOpenFile);
    connect(ui->saveFileButton, &QPushButton::clicked, this, &MainWindow::onSaveFile);
    connect(ui->saveLexerButton, &QPushButton::clicked, this, &MainWindow::onSaveLexer);
    connect(ui->viewLexButton, &QPushButton::clicked, this, &MainWindow::onViewLexFile);
    
    // 连接第二部分的信号槽
    connect(ui->openGrammarButton, &QPushButton::clicked, this, &MainWindow::onOpenGrammarFile);
    connect(ui->saveGrammarButton, &QPushButton::clicked, this, &MainWindow::onSaveGrammarFile);
    connect(ui->calculateFirstFollowButton, &QPushButton::clicked, this, &MainWindow::onCalculateFirstFollow);
    connect(ui->buildLR0Button, &QPushButton::clicked, this, &MainWindow::onBuildLR0);
    connect(ui->analyzeSLR1Button, &QPushButton::clicked, this, &MainWindow::onAnalyzeSLR1);
    connect(ui->buildLR1Button, &QPushButton::clicked, this, &MainWindow::onBuildLR1);
    connect(ui->clearGrammarButton, &QPushButton::clicked, this, &MainWindow::onClearGrammar);
    
    // 连接语法分析的信号槽
    connect(ui->openSourceButton, &QPushButton::clicked, this, &MainWindow::onOpenSourceFile);
    connect(ui->saveSourceButton, &QPushButton::clicked, this, &MainWindow::onSaveSourceFile);
    connect(ui->parseSourceButton, &QPushButton::clicked, this, &MainWindow::onParseSource);
    connect(ui->clearSourceButton, &QPushButton::clicked, this, &MainWindow::onClearSource);
    
    // 设置所有表格属性
    setupTable(ui->nfaTable);
    setupTable(ui->dfaTable);
    setupTable(ui->minDfaTable);
    setupTable(ui->firstFollowTable);
    setupTable(ui->lr0Table);
    setupTable(ui->lr1Table);
    setupTable(ui->lr1ParseTable);
    setupTable(ui->parseStepsTable);
    
    // **新增：为所有控件设置平滑滚动**
    setupSmoothScrolling();
    
    // 默认显示第一部分
    ui->mainTabWidget->setCurrentIndex(0);
    
    // 设置语法分析的Splitter比例为3:7
    if (ui->splitter_syntax) {
        ui->splitter_syntax->setStretchFactor(0, 3);
        ui->splitter_syntax->setStretchFactor(1, 7);
    }
}

MainWindow::~MainWindow()
{
    if (syntaxTree) {
        delete syntaxTree;
    }
    if (astTree) {
        delete astTree;
    }
    delete treeBuilder;
    delete lr1Parser;
    delete lr1Builder;
    delete slr1Analyzer;
    delete lr0Builder;
    delete firstFollowCalc;
    delete grammar;
    delete lexerGenerator;
    delete dfaBuilder;
    delete nfaBuilder;
    delete ui;
}

void MainWindow::setupTable(QTableWidget* table) {
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->horizontalHeader()->setStretchLastSection(true);
    
    // **新增：启用平滑滚动**
    table->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    table->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
}

// **新增：设置平滑滚动的函数**
void MainWindow::setupSmoothScrolling() {
    // 第一部分 - 词法分析器
    // 表格
    setupTableSmoothScroll(ui->nfaTable);
    setupTableSmoothScroll(ui->dfaTable);
    setupTableSmoothScroll(ui->minDfaTable);
    
    // 文本编辑器
    setupTextEditSmoothScroll(ui->regexInput);
    setupTextEditSmoothScroll(ui->lexerCodeDisplay);
    setupTextEditSmoothScroll(ui->lexFileDisplay);
    
    // 第二部分 - 语法分析器
    // BNF文法分析
    setupTextEditSmoothScroll(ui->grammarInput);
    setupTableSmoothScroll(ui->firstFollowTable);
    setupTableSmoothScroll(ui->lr0Table);
    setupTextEditSmoothScroll(ui->slr1DetailText);
    setupTableSmoothScroll(ui->lr1Table);
    setupTableSmoothScroll(ui->lr1ParseTable);
    
    // 语法分析
    setupTextEditSmoothScroll(ui->sourceInput);
    setupTableSmoothScroll(ui->parseStepsTable);
    
    // 语法树（QTreeWidget）
    if (ui->syntaxTreeWidget) {
        ui->syntaxTreeWidget->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
        ui->syntaxTreeWidget->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
        // 设置更小的滚动步长
        ui->syntaxTreeWidget->verticalScrollBar()->setSingleStep(20);
    }
}

void MainWindow::setupTableSmoothScroll(QTableWidget* table) {
    if (!table) return;
    
    table->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    table->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    
    if (table->verticalScrollBar()) {
        table->verticalScrollBar()->setSingleStep(20);
        // **可选：启用滚动条动画**
        table->verticalScrollBar()->setStyle(QApplication::style());
    }
    if (table->horizontalScrollBar()) {
        table->horizontalScrollBar()->setSingleStep(20);
    }
}

void MainWindow::setupTextEditSmoothScroll(QTextEdit* textEdit) {
    if (!textEdit) return;
    
    // 设置滚动条的单步步长
    if (textEdit->verticalScrollBar()) {
        textEdit->verticalScrollBar()->setSingleStep(20);
    }
    if (textEdit->horizontalScrollBar()) {
        textEdit->horizontalScrollBar()->setSingleStep(20);
    }
}

void MainWindow::onOpenFile() {
    QString fileName = QFileDialog::getOpenFileName(
        this,
        "打开正则表达式文件",
        "",
        "文本文件 (*.txt);;所有文件 (*.*)"
    );
    
    if (fileName.isEmpty()) {
        return;
    }
    
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "错误", "无法打开文件: " + file.errorString());
        return;
    }
    
    QTextStream in(&file);
    in.setCodec("UTF-8");
    QString content = in.readAll();
    file.close();
    
    ui->regexInput->setText(content);
    currentFilePath = fileName;
    ui->statusbar->showMessage("已打开文件: " + fileName, 3000);
}

void MainWindow::onSaveFile() {
    QString fileName = currentFilePath;
    
    if (fileName.isEmpty()) {
        fileName = QFileDialog::getSaveFileName(
            this,
            "保存正则表达式文件",
            "",
            "文本文件 (*.txt);;所有文件 (*.*)"
        );
        
        if (fileName.isEmpty()) {
            return;
        }
        
        // 如果用户没有添加扩展名，自动添加.txt
        if (!fileName.endsWith(".txt", Qt::CaseInsensitive)) {
            fileName += ".txt";
        }
    }
    
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "错误", "无法保存文件: " + file.errorString());
        return;
    }
    
    QTextStream out(&file);
    out.setCodec("UTF-8");
    out << ui->regexInput->toPlainText();
    file.close();
    
    currentFilePath = fileName;
    ui->statusbar->showMessage("已保存文件: " + fileName, 3000);
}

RegexRule MainWindow::parseRule(const QString& line) {
    RegexRule rule;
    
    // 格式: _NAME123 = regex 或 _NAME123S = regex
    int equalsPos = line.indexOf('=');
    if (equalsPos == -1) {
        throw std::runtime_error("规则格式错误：缺少等号");
    }
    
    QString nameWithCode = line.left(equalsPos).trimmed();
    rule.regex = line.mid(equalsPos + 1).trimmed();  // 获取=后的所有内容
    
    qDebug() << "parseRule: 规则名称:" << nameWithCode << "正则表达式:" << rule.regex;
    
    // 解析名称和编码
    QRegularExpression re("^(_?[A-Z_]+)(\\d+)(S?)$");
    QRegularExpressionMatch match = re.match(nameWithCode);
    
    if (match.hasMatch()) {
        rule.name = match.captured(1);
        rule.tokenCode = match.captured(2).toInt();
        rule.isMultiSymbol = !match.captured(3).isEmpty();
    } else {
        // 如果没有编码，使用完整名称
        rule.name = nameWithCode;
        rule.tokenCode = 0;
        rule.isMultiSymbol = false;
    }
    
    return rule;
}

void MainWindow::displayDFAInTable(const DFA& dfa, QTableWidget* table) {
    table->clear();
    
    // 获取所有状态ID并排序
    QList<int> stateIds = dfa.states.keys();
    std::sort(stateIds.begin(), stateIds.end());
    
    // 获取所有输入符号并排序
    QList<QChar> charList = dfa.alphabet.values();
    std::sort(charList.begin(), charList.end());
    
    // 设置表格大小: 状态 + 各字符转换
    int columnCount = 1 + charList.size();
    table->setRowCount(stateIds.size());
    table->setColumnCount(columnCount);
    
    // 设置表头
    QStringList headers;
    headers << "状态";
    for (QChar c : charList) {
        QString charStr;
        if (c.isPrint() && c != ' ') {
            charStr = QString(c);
        } else if (c == ' ') {
            charStr = "空格";
        } else if (c == '\t') {
            charStr = "\\t";
        } else if (c == '\n') {
            charStr = "\\n";
        } else if (c == '\r') {
            charStr = "\\r";
        } else {
            charStr = QString("\\x%1").arg((int)c.unicode(), 2, 16, QChar('0'));
        }
        headers << charStr;
    }
    table->setHorizontalHeaderLabels(headers);
    
    // 填充表格数据
    for (int row = 0; row < stateIds.size(); row++) {
        int stateId = stateIds[row];
        const DFAState& state = dfa.states[stateId];
        
        // 状态列
        QString stateText = QString::number(stateId);
        if (stateId == dfa.startState && state.isAccepting) {
            stateText += " (起始/接受)";
        } else if (stateId == dfa.startState) {
            stateText += " (起始)";
        } else if (state.isAccepting) {
            stateText += " (接受)";
        }
        
        QTableWidgetItem* stateItem = new QTableWidgetItem(stateText);
        stateItem->setTextAlignment(Qt::AlignCenter);
        
        // 设置背景色
        if (stateId == dfa.startState && state.isAccepting) {
            stateItem->setBackground(QColor(255, 215, 0));
            stateItem->setForeground(QColor(139, 69, 0));
        } else if (stateId == dfa.startState) {
            stateItem->setBackground(QColor(144, 238, 144));
            stateItem->setForeground(QColor(0, 100, 0));
        } else if (state.isAccepting) {
            stateItem->setBackground(QColor(255, 182, 193));
            stateItem->setForeground(QColor(139, 0, 0));
        }
        table->setItem(row, 0, stateItem);
        
        // 字符转换列
        for (int col = 0; col < charList.size(); col++) {
            QChar c = charList[col];
            QString transText = "-";
            
            if (state.transitions.contains(c)) {
                int target = state.transitions[c];
                transText = QString::number(target);
            }
            
            QTableWidgetItem* transItem = new QTableWidgetItem(transText);
            transItem->setTextAlignment(Qt::AlignCenter);
            table->setItem(row, 1 + col, transItem);
        }
    }
    
    // 调整列宽
    table->resizeColumnsToContents();
    for (int i = 0; i < table->columnCount(); i++) {
        int width = table->columnWidth(i);
        if (width < 60) {
            table->setColumnWidth(i, 60);
        }
    }
}

void MainWindow::displayNFAInTable(const NFA& nfa, const QString& ruleName) {
    ui->nfaTable->clear();
    ui->currentRuleLabel->setText(QString("当前规则: %1").arg(ruleName));
    
    // 获取所有状态ID并排序
    QList<int> stateIds = nfa.states.keys();
    std::sort(stateIds.begin(), stateIds.end());
    
    // 获取所有可能的输入符号
    QSet<QChar> allChars;
    for (const NFAState& state : nfa.states) {
        for (auto it = state.transitions.begin(); it != state.transitions.end(); ++it) {
            allChars.insert(it.key());
        }
    }
    QList<QChar> charList = allChars.values();
    std::sort(charList.begin(), charList.end());
    
    // 设置表格大小: 状态 + ε转换 + 各字符转换
    int columnCount = 2 + charList.size();
    ui->nfaTable->setRowCount(stateIds.size());
    ui->nfaTable->setColumnCount(columnCount);
    
    // 设置表头
    QStringList headers;
    headers << "状态" << "ε";
    for (QChar c : charList) {
        QString charStr;
        if (c.isPrint() && c != ' ') {
            charStr = QString(c);
        } else if (c == ' ') {
            charStr = "空格";
        } else if (c == '\t') {
            charStr = "\\t";
        } else if (c == '\n') {
            charStr = "\\n";
        } else if (c == '\r') {
            charStr = "\\r";
        } else {
            charStr = QString("\\x%1").arg((int)c.unicode(), 2, 16, QChar('0'));
        }
        headers << charStr;
    }
    ui->nfaTable->setHorizontalHeaderLabels(headers);
    
    // 填充表格数据
    for (int row = 0; row < stateIds.size(); row++) {
        int stateId = stateIds[row];
        const NFAState& state = nfa.states[stateId];
        
        // 状态列 - 合并类型显示
        QString stateText = QString::number(stateId);
        if (stateId == nfa.startState && state.isAccepting) {
            stateText += " (起始/接受)";
        } else if (stateId == nfa.startState) {
            stateText += " (起始)";
        } else if (state.isAccepting) {
            stateText += " (接受)";
        }
        
        QTableWidgetItem* stateItem = new QTableWidgetItem(stateText);
        stateItem->setTextAlignment(Qt::AlignCenter);
        
        // 设置背景色
        if (stateId == nfa.startState && state.isAccepting) {
            stateItem->setBackground(QColor(255, 215, 0)); // 金色 - 既是起始又是接受
            stateItem->setForeground(QColor(139, 69, 0));
        } else if (stateId == nfa.startState) {
            stateItem->setBackground(QColor(144, 238, 144)); // 浅绿色 - 起始状态
            stateItem->setForeground(QColor(0, 100, 0));
        } else if (state.isAccepting) {
            stateItem->setBackground(QColor(255, 182, 193)); // 浅粉色 - 接受状态
            stateItem->setForeground(QColor(139, 0, 0));
        }
        ui->nfaTable->setItem(row, 0, stateItem);
        
        // ε转换列
        QStringList epsilonTargets;
        QList<int> epsList = state.epsilonTransitions.values();
        std::sort(epsList.begin(), epsList.end());
        for (int target : epsList) {
            epsilonTargets << QString::number(target);
        }
        QString epsText = epsilonTargets.isEmpty() ? "-" : epsilonTargets.join(", ");
        QTableWidgetItem* epsItem = new QTableWidgetItem(epsText);
        epsItem->setTextAlignment(Qt::AlignCenter);
        ui->nfaTable->setItem(row, 1, epsItem);
        
        // 字符转换列
        for (int col = 0; col < charList.size(); col++) {
            QChar c = charList[col];
            QStringList targets;
            if (state.transitions.contains(c)) {
                QList<int> targetList = state.transitions[c].values();
                std::sort(targetList.begin(), targetList.end());
                for (int target : targetList) {
                    targets << QString::number(target);
                }
            }
            QString transText = targets.isEmpty() ? "-" : targets.join(", ");
            QTableWidgetItem* transItem = new QTableWidgetItem(transText);
            transItem->setTextAlignment(Qt::AlignCenter);
            ui->nfaTable->setItem(row, 2 + col, transItem);
        }
    }
    
    // 调整列宽
    ui->nfaTable->resizeColumnsToContents();
    for (int i = 0; i < ui->nfaTable->columnCount(); i++) {
        int width = ui->nfaTable->columnWidth(i);
        if (width < 60) {
            ui->nfaTable->setColumnWidth(i, 60);
        }
    }
}

QVector<TokenInfo> MainWindow::extractTokenInfo() {
    QVector<TokenInfo> tokens;
    
    for (const RegexRule& rule : rules) {
        // 跳过定义规则(letter, digit等)
        if (!rule.name.startsWith("_")) {
            continue;
        }
        
        TokenInfo token;
        token.name = rule.name;
        token.baseCode = rule.tokenCode;
        token.isMultiSymbol = rule.isMultiSymbol;
        
        // 如果是多符号规则，解析各个符号
        if (rule.isMultiSymbol) {
            QStringList parts = rule.regex.split('|', Qt::SkipEmptyParts);
            for (QString part : parts) {
                part = part.trimmed();
                // 去除转义符
                part.replace("\\", "");
                token.symbols.append(part);
            }
        }
        
        tokens.append(token);
    }
    
    return tokens;
}

bool MainWindow::isDefinitionRule(const QString& name) {
    // 定义规则不以 _ 开头
    return !name.startsWith("_");
}

QString MainWindow::expandRegex(const QString& regex) {
    QString result = regex;
    bool changed = true;
    int maxIterations = 100;  // 防止无限循环
    int iteration = 0;
    
    qDebug() << "\n【展开开始】原始正则:" << regex;
    
    while (changed && iteration < maxIterations) {
        changed = false;
        iteration++;
        
        qDebug() << "  迭代" << iteration << ":" << result;
        
        // **修复1：使用更精确的正则表达式匹配 {name}**
        QRegularExpression re("\\{([a-zA-Z_][a-zA-Z0-9_]*)\\}");
        QRegularExpressionMatchIterator it = re.globalMatch(result);
        
        // **修复2：收集所有匹配项，从后往前替换（避免位置偏移）**
        QList<QRegularExpressionMatch> matches;
        while (it.hasNext()) {
            matches.prepend(it.next());  // 前插，实现从后往前
        }
        
        // **修复3：逐个替换**
        for (const QRegularExpressionMatch& match : matches) {
            QString macroName = match.captured(1);  // 提取宏名（不含大括号）
            int start = match.capturedStart();
            int length = match.capturedLength();
            
            if (regexDefinitions.contains(macroName)) {
                QString macroValue = regexDefinitions[macroName];
                
                // **修复4：智能括号保护**
                // 如果宏值包含运算符（| * + ?），且自身没有被括号完全包围，则添加括号
                QString replacement = macroValue;
                bool needsParentheses = false;
                
                // 检查是否包含需要保护的运算符
                if (macroValue.contains('|') || macroValue.contains('*') || 
                    macroValue.contains('+') || macroValue.contains('?')) {
                    
                    // 检查是否已经被完整括号包围
                    if (!(macroValue.startsWith('(') && macroValue.endsWith(')') && 
                          isBalancedParentheses(macroValue))) {
                        needsParentheses = true;
                    }
                }
                
                if (needsParentheses) {
                    replacement = "(" + macroValue + ")";
                    qDebug() << "    展开 {" << macroName << "} -> " << replacement << " (添加括号保护)";
                } else {
                    qDebug() << "    展开 {" << macroName << "} -> " << replacement;
                }
                
                result.replace(start, length, replacement);
                changed = true;
            } else {
                qDebug() << "    警告: 未定义的宏引用 {" << macroName << "}";
            }
        }
    }
    
    if (iteration >= maxIterations) {
        qDebug() << "  警告: 展开超过最大迭代次数，可能存在循环引用";
    }
    
    qDebug() << "【展开完成】最终结果:" << result << "\n";
    
    return result;
}

// **新增：检查括号是否平衡的辅助函数**
bool MainWindow::isBalancedParentheses(const QString& str) {
    int depth = 0;
    for (int i = 0; i < str.length(); i++) {
        if (str[i] == '(') {
            depth++;
        } else if (str[i] == ')') {
            depth--;
            if (depth < 0) return false;  // 右括号多了
        }
    }
    return depth == 0;  // 必须完全平衡
}

void MainWindow::onBuildNFA() {
    QString input = ui->regexInput->toPlainText().trimmed();
    
    if (input.isEmpty()) {
        QMessageBox::warning(this, "警告", "请输入正则表达式规则!");
        return;
    }
    
    try {
        rules.clear();
        regexDefinitions.clear();
        QVector<NFA> individualNFAs;
        
        qDebug() << "\n========================================";
        qDebug() << "=== 开始处理正则表达式规则 ===";
        qDebug() << "========================================";
        
        // 处理多行输入
        QStringList lines = input.split('\n', Qt::SkipEmptyParts);
        
        // 阶段1：收集所有定义（按顺序）
        qDebug() << "\n【阶段1：收集宏定义】";
        for (const QString& line : lines) {
            QString trimmedLine = line.trimmed();
            
            if (trimmedLine.isEmpty() || trimmedLine.startsWith("//")) {
                continue;
            }
            
            int equalsPos = trimmedLine.indexOf('=');
            if (equalsPos == -1) {
                qDebug() << "  跳过无效行:" << trimmedLine;
                continue;
            }
            
            QString nameWithCode = trimmedLine.left(equalsPos).trimmed();
            QString regex = trimmedLine.mid(equalsPos + 1).trimmed();
            
            QString pureName = nameWithCode;
            pureName.remove(QRegularExpression("\\d+S?$"));
            
            if (isDefinitionRule(pureName)) {
                QString expandedRegex = expandRegex(regex);
                regexDefinitions[pureName] = expandedRegex;
                qDebug() << "  定义宏: " << pureName << " = " << expandedRegex;
            }
        }
        
        qDebug() << "\n定义表总计: " << regexDefinitions.size() << " 个宏";
        
        // 阶段2：处理Token规则
        qDebug() << "\n【阶段2：构建Token的NFA】";
        for (const QString& line : lines) {
            QString trimmedLine = line.trimmed();
            
            if (trimmedLine.isEmpty() || trimmedLine.startsWith("//")) {
                continue;
            }
            
            int equalsPos = trimmedLine.indexOf('=');
            if (equalsPos == -1) continue;
            
            QString nameWithCode = trimmedLine.left(equalsPos).trimmed();
            QString regex = trimmedLine.mid(equalsPos + 1).trimmed();
            
            QString pureName = nameWithCode;
            pureName.remove(QRegularExpression("\\d+S?$"));
            
            if (isDefinitionRule(pureName)) {
                continue;
            }
            
            qDebug() << "\n处理Token规则: " << nameWithCode;
            
            RegexRule rule = parseRule(trimmedLine);
            
            QString originalRegex = rule.regex;
            QString expandedRegex = expandRegex(rule.regex);
            rule.regex = expandedRegex;
            
            if (originalRegex != expandedRegex) {
                qDebug() << "  展开前: " << originalRegex;
                qDebug() << "  展开后: " << expandedRegex;
            }
            
            qDebug() << "  构造NFA...";
            rule.nfa = nfaBuilder->buildFromRegex(rule.regex);
            qDebug() << "  NFA构造完成，状态数: " << rule.nfa.states.size();
            
            rules.append(rule);
            individualNFAs.append(rule.nfa);
        }
        
        if (rules.isEmpty()) {
            QMessageBox::warning(this, "警告", "没有有效的Token规则!");
            return;
        }
        
        qDebug() << "\n【阶段3：合并所有NFA】";
        if (individualNFAs.size() > 1) {
            mergedNFA = nfaBuilder->mergeMultipleNFAs(individualNFAs);
            qDebug() << "所有NFA已合并，总状态数: " << mergedNFA.states.size();
        } else {
            mergedNFA = individualNFAs[0];
            qDebug() << "只有一个NFA，无需合并";
        }
        
        qDebug() << "\n【阶段4：构造DFA】";
        mergedDFA = dfaBuilder->buildFromNFA(mergedNFA);
        qDebug() << "DFA构造完成，状态数: " << mergedDFA.states.size();
        
        qDebug() << "\n【阶段5：DFA最小化】";
        mergedMinDFA = dfaBuilder->minimizeDFA(mergedDFA);
        qDebug() << "最小化DFA构造完成，状态数: " << mergedMinDFA.states.size();
        
        // 显示结果
        QString displayName = QString("汇总 (%1个Token, %2个定义)")
            .arg(rules.size())
            .arg(regexDefinitions.size());
        ui->currentRuleLabel->setText(QString("当前显示: %1").arg(displayName));
        
        // 在三个标签页中分别显示
        displayNFAInTable(mergedNFA, displayName);
        displayDFAInTable(mergedDFA, ui->dfaTable);
        displayDFAInTable(mergedMinDFA, ui->minDfaTable);
        
        qDebug() << "\n【阶段6：生成词法分析器代码】";
        QVector<TokenInfo> tokenInfos = extractTokenInfo();
        generatedLexerCode = lexerGenerator->generateLexer(mergedMinDFA, tokenInfos);
        ui->lexerCodeDisplay->setText(generatedLexerCode);
        qDebug() << "词法分析器代码生成完成";
        
        qDebug() << "\n========================================";
        qDebug() << "=== 处理完成 ===";
        qDebug() << "========================================\n";
        
        // **新增：自动切换到NFA标签页**
        ui->tabWidget->setCurrentIndex(0);  // 0 = NFA标签页
        
        ui->statusbar->showMessage(QString("成功! Token: %1, 定义: %2")
            .arg(rules.size())
            .arg(regexDefinitions.size()), 5000);
        
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "错误", QString("解析失败: %1").arg(e.what()));
        qDebug() << "错误:" << e.what();
    } catch (...) {
        QMessageBox::critical(this, "错误", "正则表达式解析失败!");
        qDebug() << "未知错误";
    }
}

void MainWindow::onSaveLexer() {
    if (generatedLexerCode.isEmpty()) {
        QMessageBox::warning(this, "警告", "请先生成词法分析器!");
        return;
    }
    
    // 创建generated文件夹（如果不存在）
    QString generatedDir = QCoreApplication::applicationDirPath() + "/generated";
    QDir dir;
    if (!dir.exists(generatedDir)) {
        dir.mkpath(generatedDir);
    }
    
    // 默认保存路径
    QString defaultPath = generatedDir + "/lexer.cpp";
    
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "保存词法分析器源代码",
        defaultPath,
        "C++ 源文件 (*.cpp);;所有文件 (*.*)"
    );
    
    if (fileName.isEmpty()) {
        return;
    }
    
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "错误", "无法保存文件: " + file.errorString());
        return;
    }
    
    QTextStream out(&file);
    out.setCodec("UTF-8");
    out.setGenerateByteOrderMark(true);
    out << generatedLexerCode;
    file.close();
    
    ui->statusbar->showMessage("词法分析器已保存到: " + fileName, 3000);
    
    // 同时保存编译说明
    QFileInfo fileInfo(fileName);
    QString readmePath = fileInfo.path() + "/README.txt";
    QFile readmeFile(readmePath);
    if (readmeFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream readme(&readmeFile);
        readme.setCodec("UTF-8");
        readme.setGenerateByteOrderMark(true);
        readme << "Windows:\n";
        readme << "g++ lexer.cpp -o lexer.exe\n";
        readme << ".\\lexer.exe sample.tny sample.lex\n";
        readme << "\n";
        readme << "Linux/macOS:\n";
        readme << "g++ lexer.cpp -o lexer\n";
        readme << "./lexer sample.tny sample.lex\n";
        readmeFile.close();
    }
}

void MainWindow::onViewLexFile() {
    // 创建generated文件夹（如果不存在）
    QString generatedDir = QCoreApplication::applicationDirPath() + "/generated";
    QDir dir;
    if (!dir.exists(generatedDir)) {
        dir.mkpath(generatedDir);
    }
    
    // 默认打开路径为generated文件夹
    QString fileName = QFileDialog::getOpenFileName(
        this,
        "选择Lex文件",
        generatedDir,
        "Lex 文件 (*.lex);;所有文件 (*.*)"
    );
    
    if (fileName.isEmpty()) {
        return;
    }
    
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "错误", "无法打开文件: " + file.errorString());
        return;
    }
    
    QTextStream in(&file);
    in.setCodec("UTF-8");
    QString content = in.readAll();
    file.close();
    
    // 显示文件内容
    ui->lexFileDisplay->setText(content);
    ui->lexFilePathLabel->setText("当前Lex文件: " + fileName);
    
    // 切换到Lex文件标签页
    ui->tabWidget->setCurrentWidget(ui->lexFileTab);
    
    ui->statusbar->showMessage("已加载Lex文件: " + fileName, 3000);
}

void MainWindow::onClear() {
    ui->regexInput->clear();
    ui->nfaTable->clear();
    ui->nfaTable->setRowCount(0);
    ui->nfaTable->setColumnCount(0);
    ui->dfaTable->clear();
    ui->dfaTable->setRowCount(0);
    ui->dfaTable->setColumnCount(0);
    ui->minDfaTable->clear();
    ui->minDfaTable->setRowCount(0);
    ui->minDfaTable->setColumnCount(0);
    ui->lexerCodeDisplay->clear();
    ui->lexFileDisplay->clear();
    ui->lexFilePathLabel->setText("当前Lex文件: 未加载");
    ui->currentRuleLabel->setText("当前规则: 未选择");
    rules.clear();
    regexDefinitions.clear();
    currentFilePath.clear();
    generatedLexerCode.clear();
    
    ui->statusbar->showMessage("已清空", 2000);
}

void MainWindow::onLoadTinyRules() {
    QString allRules;
    allRules += "// TINY语言词法规则\n";
    allRules += "// 说明: _NAME编码 = 正则表达式\n";
    allRules += "// 编码后加S表示多符号规则\n\n";
    
    allRules += "// (A) 定义\n";
    allRules += "letter = [a-zA-Z]\n";
    allRules += "digit = [0-9]\n\n";
    
    allRules += "// (B) 忽略规则 (Token Code 0)\n";
    allRules += "_WHITESPACE0 = [ \\t\\n\\r]+\n";
    allRules += "_COMMENT0 = \\{[^\\}]*\\}\n\n";
    
    allRules += "// (C) 关键词\n";
    allRules += "_IF100 = (i|I)(f|F)\n";
    allRules += "_THEN101 = (t|T)(h|H)(e|E)(n|N)\n";
    allRules += "_ELSE102 = (e|E)(l|L)(s|S)(e|E)\n";
    allRules += "_END103 = (e|E)(n|N)(d|D)\n";
    allRules += "_REPEAT104 = (r|R)(e|E)(p|P)(e|E)(a|A)(t|T)\n";
    allRules += "_UNTIL105 = (u|U)(n|N)(t|T)(i|I)(l|L)\n";
    allRules += "_READ106 = (r|R)(e|E)(a|A)(d|D)\n";
    allRules += "_WRITE107 = (w|W)(r|R)(i|I)(t|T)(e|E)\n\n";
    
    allRules += "// (D) 标识符和数字\n";
    allRules += "_ID200 = [a-zA-Z]([a-zA-Z]|[0-9])*\n";
    allRules += "_NUM201 = [0-9]+\n\n";
    
    allRules += "// (E) 专用符号 (多符号规则)\n";
    allRules += "_SYMBOLS300S = <>|<=|>=|:=|<|>|=|\\+|-|\\*|/|%|\\^|;|\\(|\\)\n";
    
    ui->regexInput->setText(allRules);
    ui->statusbar->showMessage("已加载TINY语言规则，点击'转换'按钮开始分析", 5000);
}

// 第二部分实现
void MainWindow::onOpenGrammarFile() {
    QString fileName = QFileDialog::getOpenFileName(
        this,
        "打开文法文件",
        "",
        "文本文件 (*.txt *.bnf);;所有文件 (*.*)"
    );
    
    if (fileName.isEmpty()) {
        return;
    }
    
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "错误", "无法打开文件: " + file.errorString());
        return;
    }
    
    QTextStream in(&file);
    in.setCodec("UTF-8");
    QString content = in.readAll();
    file.close();
    
    ui->grammarInput->setText(content);
    currentGrammarFilePath = fileName;
    ui->statusbar->showMessage("已打开文法文件: " + fileName, 3000);
}

void MainWindow::onSaveGrammarFile() {
    QString fileName = currentGrammarFilePath;
    
    if (fileName.isEmpty()) {
        fileName = QFileDialog::getSaveFileName(
            this,
            "保存文法文件",
            "",
            "文本文件 (*.txt *.bnf);;所有文件 (*.*)"
        );
        
        if (fileName.isEmpty()) {
            return;
        }
    }
    
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "错误", "无法保存文件: " + file.errorString());
        return;
    }
    
    QTextStream out(&file);
    out.setCodec("UTF-8");
    out << ui->grammarInput->toPlainText();
    file.close();
    
    currentGrammarFilePath = fileName;
    ui->statusbar->showMessage("已保存文法文件: " + fileName, 3000);
}

void MainWindow::onCalculateFirstFollow() {
    QString grammarText = ui->grammarInput->toPlainText().trimmed();
    
    if (grammarText.isEmpty()) {
        QMessageBox::warning(this, "警告", "请输入文法!");
        return;
    }
    
    // 解析文法
    QString errorMsg;
    if (!grammar->parseFromText(grammarText, errorMsg)) {
        QMessageBox::critical(this, "错误", "文法解析失败: " + errorMsg);
        return;
    }
    
    // 计算First和Follow集合
    if (firstFollowCalc) {
        delete firstFollowCalc;
    }
    firstFollowCalc = new FirstFollowCalculator(*grammar);
    firstFollowCalc->calculateFirst();
    firstFollowCalc->calculateFollow();
    
    // 显示结果
    displayFirstFollowSets();
    
    // 切换到First和Follow集合标签页
    ui->grammarTabWidget->setCurrentWidget(ui->firstFollowTab);
    
    ui->grammarStatusLabel->setText(QString("文法状态: 已加载 (起始符号: %1, 产生式: %2个)")
        .arg(grammar->getStartSymbol())
        .arg(grammar->getProductions().size()));
    
    ui->statusbar->showMessage("First和Follow集合计算完成!", 3000);
}

void MainWindow::displayFirstFollowSets() {
    ui->firstFollowTable->clearContents();
    
    QSet<QString> nonTerminals = grammar->getNonTerminals();
    QList<QString> ntList = nonTerminals.values();
    std::sort(ntList.begin(), ntList.end());
    
    ui->firstFollowTable->setRowCount(ntList.size());
    
    QMap<QString, QSet<QString>> firstSets = firstFollowCalc->getAllFirst();
    QMap<QString, QSet<QString>> followSets = firstFollowCalc->getAllFollow();
    
    for (int row = 0; row < ntList.size(); row++) {
        QString nt = ntList[row];
        
        // 非终结符
        QTableWidgetItem* ntItem = new QTableWidgetItem(nt);
        ntItem->setTextAlignment(Qt::AlignCenter);
        if (nt == grammar->getStartSymbol()) {
            ntItem->setBackground(QColor(144, 238, 144));
            ntItem->setForeground(QColor(0, 100, 0));
        }
        ui->firstFollowTable->setItem(row, 0, ntItem);
        
        // First集合
        QList<QString> firstList = firstSets[nt].values();
        std::sort(firstList.begin(), firstList.end());
        QString firstStr = "{ " + QStringList(firstList).join(", ") + " }";
        QTableWidgetItem* firstItem = new QTableWidgetItem(firstStr);
        firstItem->setTextAlignment(Qt::AlignCenter);
        ui->firstFollowTable->setItem(row, 1, firstItem);
        
        // Follow集合
        QList<QString> followList = followSets[nt].values();
        std::sort(followList.begin(), followList.end());
        QString followStr = "{ " + QStringList(followList).join(", ") + " }";
        QTableWidgetItem* followItem = new QTableWidgetItem(followStr);
        followItem->setTextAlignment(Qt::AlignCenter);
        ui->firstFollowTable->setItem(row, 2, followItem);
    }
    
    // 调整列宽
    ui->firstFollowTable->resizeColumnsToContents();
}

void MainWindow::onBuildLR0() {
    QString grammarText = ui->grammarInput->toPlainText().trimmed();
    
    if (grammarText.isEmpty()) {
        QMessageBox::warning(this, "警告", "请输入文法!");
        return;
    }
    
    // 解析文法
    QString errorMsg;
    if (!grammar->parseFromText(grammarText, errorMsg)) {
        QMessageBox::critical(this, "错误", "文法解析失败: " + errorMsg);
        return;
    }
    
    // 构造LR(0)自动机
    if (lr0Builder) {
        delete lr0Builder;
    }
    lr0Builder = new LR0Builder(*grammar);
    lr0DFA = lr0Builder->build();
    
    // 显示结果
    displayLR0DFA();
    
    // 切换到LR(0)标签页
    ui->grammarTabWidget->setCurrentWidget(ui->lr0Tab);
    
    ui->statusbar->showMessage("LR(0)自动机构造完成!", 3000);
}

void MainWindow::displayLR0DFA() {
    ui->lr0Table->clear();
    
    if (lr0DFA.states.isEmpty()) {
        return;
    }
    
    // 获取所有状态ID并排序
    QList<int> stateIds = lr0DFA.states.keys();
    std::sort(stateIds.begin(), stateIds.end());
    
    // 获取所有符号
    QSet<QString> symbols = lr0DFA.grammar->getNonTerminals();
    symbols.unite(lr0DFA.grammar->getTerminals());
    QList<QString> symbolList = symbols.values();
    std::sort(symbolList.begin(), symbolList.end());
    
    // 设置表格: 状态 + 项目集 + 各符号的转换
    ui->lr0Table->setRowCount(stateIds.size());
    ui->lr0Table->setColumnCount(2 + symbolList.size());
    
    // 设置表头
    QStringList headers;
    headers << "状态ID" << "项目集";
    for (const QString& symbol : symbolList) {
        headers << symbol;
    }
    ui->lr0Table->setHorizontalHeaderLabels(headers);
    
    // 更新信息标签
    ui->lr0InfoLabel->setText(QString("LR(0)自动机信息: 共%1个状态, 起始状态: I%2")
        .arg(lr0DFA.states.size())
        .arg(lr0DFA.startState));
    
    // 填充表格
    for (int row = 0; row < stateIds.size(); row++) {
        int stateId = stateIds[row];
        const LR0State& state = lr0DFA.states[stateId];
        
        // 状态ID列
        QString stateText = QString("I%1").arg(stateId);
        QTableWidgetItem* idItem = new QTableWidgetItem(stateText);
        idItem->setTextAlignment(Qt::AlignCenter);
        
        // 高亮起始状态
        if (stateId == lr0DFA.startState) {
            idItem->setBackground(QColor(144, 238, 144));
            idItem->setForeground(QColor(0, 100, 0));
        }
        ui->lr0Table->setItem(row, 0, idItem);
        
        // 项目集列
        QStringList itemStrings;
        QList<LR0Item> items = state.items.values();
        std::sort(items.begin(), items.end());
        
        for (const LR0Item& item : items) {
            itemStrings << item.toString(*lr0DFA.grammar);
        }
        
        QString itemsText = itemStrings.join("\n");
        QTableWidgetItem* itemsItem = new QTableWidgetItem(itemsText);
        itemsItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        ui->lr0Table->setItem(row, 1, itemsItem);
        
        // 转换列
        for (int col = 0; col < symbolList.size(); col++) {
            QString symbol = symbolList[col];
            QString transText = "-";
            
            if (state.transitions.contains(symbol)) {
                int targetId = state.transitions[symbol];
                transText = QString("I%1").arg(targetId);
            }
            
            QTableWidgetItem* transItem = new QTableWidgetItem(transText);
            transItem->setTextAlignment(Qt::AlignCenter);
            ui->lr0Table->setItem(row, 2 + col, transItem);
        }
    }
    
    // 调整列宽
    ui->lr0Table->resizeColumnsToContents();
    
    // 设置项目集列的最小宽度
    ui->lr0Table->setColumnWidth(1, 300);
    
    // 调整行高以适应多行项目集
    for (int row = 0; row < ui->lr0Table->rowCount(); row++) {
        QTableWidgetItem* item = ui->lr0Table->item(row, 1);
        if (item) {
            int lineCount = item->text().count('\n') + 1;
            ui->lr0Table->setRowHeight(row, lineCount * 25 + 10);
        }
    }
}

void MainWindow::onAnalyzeSLR1() {
    QString grammarText = ui->grammarInput->toPlainText().trimmed();
    
    if (grammarText.isEmpty()) {
        QMessageBox::warning(this, "警告", "请输入文法!");
        return;
    }
    
    // 解析文法
    QString errorMsg;
    if (!grammar->parseFromText(grammarText, errorMsg)) {
        QMessageBox::critical(this, "错误", "文法解析失败: " + errorMsg);
        return;
    }
    
    // 确保First/Follow集合已计算
    if (!firstFollowCalc) {
        firstFollowCalc = new FirstFollowCalculator(*grammar);
        firstFollowCalc->calculateFirst();
        firstFollowCalc->calculateFollow();
    }
    
    // 确保LR(0)自动机已构建
    if (lr0DFA.states.isEmpty()) {
        if (lr0Builder) {
            delete lr0Builder;
        }
        lr0Builder = new LR0Builder(*grammar);
        lr0DFA = lr0Builder->build();
    }
    
    // 执行SLR(1)分析
    if (slr1Analyzer) {
        delete slr1Analyzer;
    }
    slr1Analyzer = new SLR1Analyzer(*grammar, lr0DFA, *firstFollowCalc);
    slr1Result = slr1Analyzer->analyze();
    
    // 显示结果
    displaySLR1Result();
    
    // 切换到SLR(1)标签页
    ui->grammarTabWidget->setCurrentWidget(ui->slr1Tab);
    
    QString statusMsg = slr1Result.isSLR1 ? 
        "该文法是SLR(1)文法!" : 
        QString("该文法不是SLR(1)文法，发现%1个冲突").arg(slr1Result.conflicts.size());
    ui->statusbar->showMessage(statusMsg, 5000);
}

void MainWindow::displaySLR1Result() {
    // 设置结果标签
    if (slr1Result.isSLR1) {
        ui->slr1ResultLabel->setText("该文法为 SLR(1) 文法");
        ui->slr1ResultLabel->setStyleSheet("QLabel { color: green; font-weight: bold; font-size: 14px; }");
    } else {
        ui->slr1ResultLabel->setText("该文法不为 SLR(1) 文法");
        ui->slr1ResultLabel->setStyleSheet("QLabel { color: red; font-weight: bold; font-size: 14px; }");
    }
    
    // 显示详细信息
    ui->slr1DetailText->setText(slr1Result.summary);
}

void MainWindow::onBuildLR1() {
    QString grammarText = ui->grammarInput->toPlainText().trimmed();
    
    if (grammarText.isEmpty()) {
        QMessageBox::warning(this, "警告", "请输入文法!");
        return;
    }
    
    // 解析文法
    QString errorMsg;
    if (!grammar->parseFromText(grammarText, errorMsg)) {
        QMessageBox::critical(this, "错误", "文法解析失败: " + errorMsg);
        return;
    }
    
    // 输出产生式列表用于调试
    qDebug() << "=== 文法产生式列表 ===";
    QVector<Production> prods = grammar->getProductions();
    for (int i = 0; i < prods.size(); i++) {
        qDebug() << "产生式" << i << ":" << prods[i].toString();
    }
    
    // 确保First/Follow集合已计算
    if (!firstFollowCalc) {
        firstFollowCalc = new FirstFollowCalculator(*grammar);
        firstFollowCalc->calculateFirst();
        firstFollowCalc->calculateFollow();
    }
    
    // 构造LR(1)自动机
    if (lr1Builder) {
        delete lr1Builder;
    }
    lr1Builder = new LR1Builder(*grammar, *firstFollowCalc);
    lr1DFA = lr1Builder->build();
    
    // 生成LR(1)分析表
    lr1ParseTable = lr1Builder->buildParseTable();
    
    // 输出关键状态的ACTION表项用于调试
    qDebug() << "=== 检查关键状态的ACTION表 ===";
    for (auto it = lr1ParseTable.action.begin(); it != lr1ParseTable.action.end(); ++it) {
        int state = it.key().first;
        QString symbol = it.key().second;
        LR1Action action = it.value();
        
        // 只输出状态6和22的动作（这两个状态涉及read-stmt）
        if (state == 6 || state == 22) {
            QString actionStr;
            if (action.type == LR1_SHIFT) {
                actionStr = QString("SHIFT %1").arg(action.value);
            } else if (action.type == LR1_REDUCE) {
                Production prod = lr1DFA.grammar->getProductions()[action.value];
                actionStr = QString("REDUCE %1 (%2)").arg(action.value).arg(prod.toString());
            } else if (action.type == LR1_ACCEPT) {
                actionStr = "ACCEPT";
            }
            qDebug() << "  ACTION[" << state << ", \"" << symbol << "\"] =" << actionStr;
        }
    }
    
    // 显示结果
    displayLR1DFA();
    displayLR1ParseTable();
    
    // 切换到LR(1) DFA标签页
    ui->grammarTabWidget->setCurrentWidget(ui->lr1DFATab);
    
    ui->statusbar->showMessage("LR(1)自动机构造完成!", 3000);
}

void MainWindow::displayLR1DFA() {
    ui->lr1Table->clear();
    
    if (lr1DFA.states.isEmpty()) {
        return;
    }
    
    // 获取所有状态ID并排序
    QList<int> stateIds = lr1DFA.states.keys();
    std::sort(stateIds.begin(), stateIds.end());
    
    // 获取所有符号
    QSet<QString> symbols = lr1DFA.grammar->getNonTerminals();
    symbols.unite(lr1DFA.grammar->getTerminals());
    QList<QString> symbolList = symbols.values();
    std::sort(symbolList.begin(), symbolList.end());
    
    // 设置表格
    ui->lr1Table->setRowCount(stateIds.size());
    ui->lr1Table->setColumnCount(2 + symbolList.size());
    
    // 设置表头
    QStringList headers;
    headers << "状态ID" << "项目集";
    for (const QString& symbol : symbolList) {
        headers << symbol;
    }
    ui->lr1Table->setHorizontalHeaderLabels(headers);
    
    // 更新信息标签
    ui->lr1InfoLabel->setText(QString("LR(1)自动机信息: 共%1个状态, 起始状态: I%2")
        .arg(lr1DFA.states.size())
        .arg(lr1DFA.startState));
    
    // 填充表格
    for (int row = 0; row < stateIds.size(); row++) {
        int stateId = stateIds[row];
        const LR1State& state = lr1DFA.states[stateId];
        
        // 状态ID列
        QString stateText = QString("I%1").arg(stateId);
        QTableWidgetItem* idItem = new QTableWidgetItem(stateText);
        idItem->setTextAlignment(Qt::AlignCenter);
        
        if (stateId == lr1DFA.startState) {
            idItem->setBackground(QColor(144, 238, 144));
            idItem->setForeground(QColor(0, 100, 0));
        }
        ui->lr1Table->setItem(row, 0, idItem);
        
        // 项目集列
        QStringList itemStrings;
        QList<LR1Item> items = state.items.values();
        std::sort(items.begin(), items.end());
        
        for (const LR1Item& item : items) {
            itemStrings << item.toString(*lr1DFA.grammar);
        }
        
        QString itemsText = itemStrings.join("\n");
        QTableWidgetItem* itemsItem = new QTableWidgetItem(itemsText);
        itemsItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        ui->lr1Table->setItem(row, 1, itemsItem);
        
        // 转换列
        for (int col = 0; col < symbolList.size(); col++) {
            QString symbol = symbolList[col];
            QString transText = "-";
            
            if (state.transitions.contains(symbol)) {
                int targetId = state.transitions[symbol];
                transText = QString("I%1").arg(targetId);
            }
            
            QTableWidgetItem* transItem = new QTableWidgetItem(transText);
            transItem->setTextAlignment(Qt::AlignCenter);
            ui->lr1Table->setItem(row, 2 + col, transItem);
        }
    }
    
    // 调整列宽
    ui->lr1Table->resizeColumnsToContents();
    ui->lr1Table->setColumnWidth(1, 400);
    
    // 调整行高
    for (int row = 0; row < ui->lr1Table->rowCount(); row++) {
        QTableWidgetItem* item = ui->lr1Table->item(row, 1);
        if (item) {
            int lineCount = item->text().count('\n') + 1;
            ui->lr1Table->setRowHeight(row, lineCount * 25 + 10);
        }
    }
}

void MainWindow::displayLR1ParseTable() {
    ui->lr1ParseTable->clear();
    
    if (lr1DFA.states.isEmpty()) {
        return;
    }
    
    // 获取所有状态ID并排序
    QList<int> stateIds = lr1DFA.states.keys();
    std::sort(stateIds.begin(), stateIds.end());
    
    // 获取终结符和非终结符
    QList<QString> terminals = lr1ParseTable.terminals.values();
    std::sort(terminals.begin(), terminals.end());
    
    QList<QString> nonTerminals = lr1ParseTable.nonTerminals.values();
    // 移除增广开始符号
    nonTerminals.removeAll(lr1DFA.grammar->getStartSymbol());
    std::sort(nonTerminals.begin(), nonTerminals.end());
    
    // 设置表格大小：状态列 + ACTION列 + GOTO列
    int actionCols = terminals.size();
    int gotoCols = nonTerminals.size();
    int totalCols = 1 + actionCols + gotoCols;
    
    // 数据行数 + 2行表头（分组行 + 符号行）
    ui->lr1ParseTable->setRowCount(stateIds.size() + 2);
    ui->lr1ParseTable->setColumnCount(totalCols);
    
    // === 第一行：分组标题（状态、ACTION、GOTO）===
    QTableWidgetItem* stateGroupItem = new QTableWidgetItem("状态");
    stateGroupItem->setTextAlignment(Qt::AlignCenter);
    stateGroupItem->setBackground(QColor(200, 200, 200));
    stateGroupItem->setFont(QFont("Arial", 10, QFont::Bold));
    ui->lr1ParseTable->setItem(0, 0, stateGroupItem);
    
    QTableWidgetItem* actionGroupItem = new QTableWidgetItem("ACTION");
    actionGroupItem->setTextAlignment(Qt::AlignCenter);
    actionGroupItem->setBackground(QColor(173, 216, 230));
    actionGroupItem->setFont(QFont("Arial", 10, QFont::Bold));
    ui->lr1ParseTable->setItem(0, 1, actionGroupItem);
    ui->lr1ParseTable->setSpan(0, 1, 1, actionCols);  // 合并ACTION列
    
    if (gotoCols > 0) {
        QTableWidgetItem* gotoGroupItem = new QTableWidgetItem("GOTO");
        gotoGroupItem->setTextAlignment(Qt::AlignCenter);
        gotoGroupItem->setBackground(QColor(144, 238, 144));
        gotoGroupItem->setFont(QFont("Arial", 10, QFont::Bold));
        ui->lr1ParseTable->setItem(0, 1 + actionCols, gotoGroupItem);
        ui->lr1ParseTable->setSpan(0, 1 + actionCols, 1, gotoCols);  // 合并GOTO列
    }
    
    // === 第二行：具体符号（终结符和非终结符）===
    // 状态列为空
    QTableWidgetItem* emptyItem = new QTableWidgetItem("");
    emptyItem->setBackground(QColor(200, 200, 200));
    ui->lr1ParseTable->setItem(1, 0, emptyItem);
    
    int col = 1;
    
    // ACTION列的符号（终结符）
    for (const QString& term : terminals) {
        QTableWidgetItem* termItem = new QTableWidgetItem(term);
        termItem->setTextAlignment(Qt::AlignCenter);
        termItem->setBackground(QColor(173, 216, 230));
        termItem->setFont(QFont("Arial", 9, QFont::Bold));
        ui->lr1ParseTable->setItem(1, col++, termItem);
    }
    
    // GOTO列的符号（非终结符）
    for (const QString& nt : nonTerminals) {
        QTableWidgetItem* ntItem = new QTableWidgetItem(nt);
        ntItem->setTextAlignment(Qt::AlignCenter);
        ntItem->setBackground(QColor(144, 238, 144));
        ntItem->setFont(QFont("Arial", 9, QFont::Bold));
        ui->lr1ParseTable->setItem(1, col++, ntItem);
    }
    
    // === 填充数据行（从第3行开始）===
    for (int i = 0; i < stateIds.size(); i++) {
        int row = i + 2;  // 跳过两行表头
        int stateId = stateIds[i];
        
        // 状态列
        QTableWidgetItem* stateItem = new QTableWidgetItem(QString::number(stateId));
        stateItem->setTextAlignment(Qt::AlignCenter);
        stateItem->setBackground(QColor(240, 240, 240));
        ui->lr1ParseTable->setItem(row, 0, stateItem);
        
        col = 1;
        
        // ACTION列
        for (const QString& term : terminals) {
            QString actionText = "";
            
            auto key = qMakePair(stateId, term);
            if (lr1ParseTable.action.contains(key)) {
                actionText = lr1ParseTable.action[key].toString();
            }
            
            QTableWidgetItem* item = new QTableWidgetItem(actionText);
            item->setTextAlignment(Qt::AlignCenter);
            
            // 为不同类型的动作设置不同颜色
            if (actionText.startsWith("s")) {
                item->setBackground(QColor(255, 255, 200));  // 浅黄色 - 移进
            } else if (actionText.startsWith("r")) {
                item->setBackground(QColor(255, 220, 220));  // 浅红色 - 规约
            } else if (actionText == "acc") {
                item->setBackground(QColor(200, 255, 200));  // 浅绿色 - 接受
            }
            
            ui->lr1ParseTable->setItem(row, col++, item);
        }
        
        // GOTO列
        for (const QString& nt : nonTerminals) {
            QString gotoText = "";
            
            auto key = qMakePair(stateId, nt);
            if (lr1ParseTable.gotoTable.contains(key)) {
                gotoText = QString::number(lr1ParseTable.gotoTable[key]);
            }
            
            QTableWidgetItem* item = new QTableWidgetItem(gotoText);
            item->setTextAlignment(Qt::AlignCenter);
            item->setBackground(QColor(230, 255, 230));  // 浅绿色背景
            ui->lr1ParseTable->setItem(row, col++, item);
        }
    }
    
    // 调整列宽
    ui->lr1ParseTable->resizeColumnsToContents();
    
    // 确保列宽度合适
    for (int i = 0; i < ui->lr1ParseTable->columnCount(); i++) {
        int width = ui->lr1ParseTable->columnWidth(i);
        if (width < 50) {
            ui->lr1ParseTable->setColumnWidth(i, 50);
        }
    }
}

void MainWindow::onClearGrammar() {
    ui->grammarInput->clear();
    ui->firstFollowTable->clearContents();
    ui->firstFollowTable->setRowCount(0);
    ui->lr0Table->clearContents();
    ui->lr0Table->setRowCount(0);
    ui->slr1ResultLabel->setText("");
    ui->slr1DetailText->clear();
    ui->lr1Table->clearContents();
    ui->lr1Table->setRowCount(0);
    ui->lr1ParseTable->clearContents();
    ui->lr1ParseTable->setRowCount(0);
    ui->grammarStatusLabel->setText("文法状态: 未加载");
    ui->lr0InfoLabel->setText("LR(0)自动机信息: 未构建");
    ui->lr1InfoLabel->setText("LR(1)自动机信息: 未构建");
    currentGrammarFilePath.clear();
    
    if (lr1Builder) {
        delete lr1Builder;
        lr1Builder = nullptr;
    }
    
    if (slr1Analyzer) {
        delete slr1Analyzer;
        slr1Analyzer = nullptr;
    }
    
    if (firstFollowCalc) {
        delete firstFollowCalc;
        firstFollowCalc = nullptr;
    }
    
    if (lr0Builder) {
        delete lr0Builder;
        lr0Builder = nullptr;
    }
    
    lr0DFA.states.clear();
    lr1DFA.states.clear();
    slr1Result = SLR1AnalysisResult();
    
    ui->statusbar->showMessage("已清空", 2000);
}

QMap<int, QString> MainWindow::buildTokenMapping() {
    QMap<int, QString> mapping;
    
    // 获取文法中的所有终结符
    QSet<QString> terminals;
    if (grammar) {
        terminals = grammar->getTerminals();
    }
    
    qDebug() << "文法中的终结符:" << terminals;
    
    // 从第一部分的规则中提取Token映射
    for (const RegexRule& rule : rules) {
        if (!rule.name.startsWith("_")) {
            continue;
        }
        
        QString tokenName = rule.name;
        if (tokenName.startsWith("_")) {
            tokenName = tokenName.mid(1);
        }
        
        // 移除尾部的数字和S
        QString baseName = tokenName;
        baseName.remove(QRegularExpression("\\d+S?$"));
        
        if (rule.isMultiSymbol) {
            // 多符号规则 - 需要解析regex
            QStringList parts = rule.regex.split('|', Qt::SkipEmptyParts);
            int currentCode = rule.tokenCode;
            for (QString part : parts) {
                part = part.trimmed();
                // 去除转义符
                part.replace("\\", "");
                
                // 直接使用符号本身
                mapping[currentCode] = part;
                currentCode++;
            }
        } else {
            // 单个Token - 智能匹配文法中的终结符
            QString symbolName;
            
            if (baseName == "ID") {
                // 尝试匹配文法中的标识符符号
                if (terminals.contains("identifier")) {
                    symbolName = "identifier";
                } else if (terminals.contains("id")) {
                    symbolName = "id";
                } else if (terminals.contains("ID")) {
                    symbolName = "ID";
                } else {
                    symbolName = "id";  // 默认
                }
            } else if (baseName == "NUM") {
                // 尝试匹配文法中的数字符号
                if (terminals.contains("number")) {
                    symbolName = "number";
                } else if (terminals.contains("num")) {
                    symbolName = "num";
                } else if (terminals.contains("NUM")) {
                    symbolName = "NUM";
                } else {
                    symbolName = "num";  // 默认
                }
            } else if (baseName.startsWith("WHITESPACE") || baseName.startsWith("COMMENT")) {
                // 忽略空白和注释
                continue;
            } else {
                // 关键字等 - 智能匹配
                QString lowerName = baseName.toLower();
                QString upperName = baseName.toUpper();
                
                if (terminals.contains(lowerName)) {
                    symbolName = lowerName;
                } else if (terminals.contains(upperName)) {
                    symbolName = upperName;
                } else if (terminals.contains(baseName)) {
                    symbolName = baseName;
                } else {
                    // 默认使用小写
                    symbolName = lowerName;
                }
            }
            
            mapping[rule.tokenCode] = symbolName;
        }
    }
    
    qDebug() << "构建Token映射，共" << mapping.size() << "个映射";
    for (auto it = mapping.begin(); it != mapping.end(); ++it) {
        qDebug() << "  " << it.key() << "->" << it.value();
    }
    
    // 检查映射的符号是否都在文法的终结符中
    if (!terminals.isEmpty()) {
        for (auto it = mapping.begin(); it != mapping.end(); ++it) {
            if (!terminals.contains(it.value())) {
                qDebug() << "警告: Token" << it.key() << "映射到" << it.value() 
                         << "，但该符号不在文法的终结符集合中";
            }
        }
    }
    
    return mapping;
}

void MainWindow::onOpenSourceFile() {
    QString fileName = QFileDialog::getOpenFileName(
        this,
        "打开源程序文件",
        "",
        "Lex文件 (*.lex);;所有文件 (*.*)"
    );
    
    if (fileName.isEmpty()) {
        return;
    }
    
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "错误", "无法打开文件: " + file.errorString());
        return;
    }
    
    QTextStream in(&file);
    in.setCodec("UTF-8");
    QString content = in.readAll();
    file.close();
    
    ui->sourceInput->setText(content);
    currentSourceFilePath = fileName;
    ui->statusbar->showMessage("已打开源程序文件: " + fileName, 3000);
}

void MainWindow::onSaveSourceFile() {
    QString fileName = currentSourceFilePath;
    
    if (fileName.isEmpty()) {
        fileName = QFileDialog::getSaveFileName(
            this,
            "保存源程序文件",
            "",
            "Lex文件 (*.lex);;所有文件 (*.*)"
        );
        
        if (fileName.isEmpty()) {
            return;
        }
    }
    
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "错误", "无法保存文件: " + file.errorString());
        return;
    }
    
    QTextStream out(&file);
    out.setCodec("UTF-8");
    out << ui->sourceInput->toPlainText();
    file.close();
    
    currentSourceFilePath = fileName;
    ui->statusbar->showMessage("已保存源程序文件: " + fileName, 3000);
}

void MainWindow::onParseSource() {
    QString sourceText = ui->sourceInput->toPlainText().trimmed();
    
    if (sourceText.isEmpty()) {
        QMessageBox::warning(this, "警告", "请输入或打开源程序文件!");
        return;
    }
    
    // 检查是否已构建LR(1)分析表
    if (lr1DFA.states.isEmpty() || lr1ParseTable.action.isEmpty()) {
        QMessageBox::warning(this, "警告", "请先在\"BNF文法分析\"标签中构建LR(1)自动机!");
        return;
    }
    
    // 检查第一部分的规则
    if (rules.isEmpty()) {
        QMessageBox::warning(this, "警告", "请先在第一部分输入正则表达式规则!");
        return;
    }
    
    // 构建Token映射
    QMap<int, QString> tokenMapping = buildTokenMapping();
    
    // 创建语法分析器 - 使用增广文法
    if (lr1Parser) {
        delete lr1Parser;
    }
    
    // 获取增广文法
    Grammar augmentedGrammar = lr1Builder->getAugmentedGrammar();
    
    // 使用增广文法创建Parser
    lr1Parser = new LR1Parser(lr1ParseTable, augmentedGrammar);
    lr1Parser->setTokenMapping(tokenMapping);
    
    // 解析lex文件
    QVector<LexToken> tokens = lr1Parser->parseLexFile(sourceText);
    
    if (tokens.isEmpty()) {
        QMessageBox::warning(this, "警告", "lex文件为空或格式错误!");
        return;
    }
    
    // 执行语法分析
    QVector<ParseStep> steps = lr1Parser->parse(tokens);
    
    // 显示分析步骤
    displayParseSteps(steps);
    
    // 构建并显示语法树
    if (treeBuilder) {
        delete treeBuilder;
    }
    treeBuilder = new SyntaxTreeBuilder(augmentedGrammar);
    
    if (syntaxTree) {
        delete syntaxTree;
        syntaxTree = nullptr;
    }
    syntaxTree = treeBuilder->buildFromParseSteps(steps, tokens);
    // displaySyntaxTree(syntaxTree);  // Don't display parse tree

    if (astTree) {
        delete astTree;
        astTree = nullptr;
    }
    astTree = treeBuilder->buildAstFromParseTree(syntaxTree);
    
    // Display AST in the syntax tree widget
    if (astTree) {
        displaySyntaxTree(astTree);  // Display AST instead of parse tree
    }
    
    // 默认显示语法分析过程标签页
   
    if (ui->parseResultTabs) {
        ui->parseResultTabs->setCurrentIndex(0);
    }
    
    // 检查是否有错误
    QString error = lr1Parser->getErrorMessage();
    if (!error.isEmpty()) {
        QMessageBox::critical(this, "语法分析错误", error);
    } else {
        ui->statusbar->showMessage("语法分析成功!", 3000);
    }
}

void MainWindow::displayParseSteps(const QVector<ParseStep>& steps) {
    ui->parseStepsTable->clear();
    ui->parseStepsTable->setRowCount(steps.size());
    ui->parseStepsTable->setColumnCount(6);
    
    QStringList headers;
    headers << "步骤" << "动作" << "状态栈" << "符号栈" << "剩余输入" << "产生式";
    ui->parseStepsTable->setHorizontalHeaderLabels(headers);
    
    for (int i = 0; i < steps.size(); i++) {
        const ParseStep& step = steps[i];
        
        // 步骤号
        QTableWidgetItem* stepItem = new QTableWidgetItem(QString::number(step.stepNumber));
        stepItem->setTextAlignment(Qt::AlignCenter);
        ui->parseStepsTable->setItem(i, 0, stepItem);
        
        // 动作
        QTableWidgetItem* actionItem = new QTableWidgetItem(step.action);
        actionItem->setTextAlignment(Qt::AlignCenter);
        ui->parseStepsTable->setItem(i, 1, actionItem);
        
        // 状态栈
        QTableWidgetItem* stackItem = new QTableWidgetItem(step.stack);
        stackItem->setTextAlignment(Qt::AlignCenter);
        ui->parseStepsTable->setItem(i, 2, stackItem);
        
        // 符号栈
        QTableWidgetItem* symbolsItem = new QTableWidgetItem(step.symbols);
        symbolsItem->setTextAlignment(Qt::AlignCenter);
        ui->parseStepsTable->setItem(i, 3, symbolsItem);
        
        // 剩余输入
        QTableWidgetItem* inputItem = new QTableWidgetItem(step.input);
        inputItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        ui->parseStepsTable->setItem(i, 4, inputItem);
        
        // 产生式
        QTableWidgetItem* prodItem = new QTableWidgetItem(step.production);
        prodItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        ui->parseStepsTable->setItem(i, 5, prodItem);
    }
    
    // 调整列宽
    ui->parseStepsTable->resizeColumnsToContents();
    ui->parseStepsTable->setColumnWidth(4, 200);
    ui->parseStepsTable->setColumnWidth(5, 200);
}

void MainWindow::displaySyntaxTree(SyntaxTreeNode* root) {
    if (!root) {
        if (ui->syntaxTreeWidget) {
            ui->syntaxTreeWidget->clear();
        }
        return;
    }
    
    // 在TreeWidget中显示
    if (ui->syntaxTreeWidget && treeBuilder) {
        treeBuilder->displayInTreeWidget(ui->syntaxTreeWidget, root);
    }
}

void MainWindow::displayAstTree(SyntaxTreeNode* root) {
    if (!ui->syntaxTreeWidget) {
        return;
    }
    if (!root) {
        ui->syntaxTreeWidget->clear();
        return;
    }
    if (treeBuilder) {
        treeBuilder->displayInTreeWidget(ui->syntaxTreeWidget, root);
    }
}

void MainWindow::onClearSource() {
    ui->sourceInput->clear();
    ui->parseStepsTable->clearContents();
    ui->parseStepsTable->setRowCount(0);
    
    if (ui->syntaxTreeWidget) {
        ui->syntaxTreeWidget->clear();
    }
    if (ui->syntaxTreeWidget) {
        ui->syntaxTreeWidget->clear();
    }
    
    currentSourceFilePath.clear();
    
    if (syntaxTree) {
        delete syntaxTree;
        syntaxTree = nullptr;
    }
    if (astTree) {
        delete astTree;
        astTree = nullptr;
    }
    
    if (treeBuilder) {
        delete treeBuilder;
        treeBuilder = nullptr;
    }
    
    if (lr1Parser) {
        delete lr1Parser;
        lr1Parser = nullptr;
    }
    
    ui->statusbar->showMessage("已清空", 2000);
}
