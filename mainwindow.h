/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：mainwindow.h
 * 标识符：SCNU_CS_QLW_MAINWINDOW_H_001
 * 摘要/模块功能说明：主窗口类声明，提供 UI 与交互槽函数
 *
 * (3) 当前版本与作者信息
 * 当前版本号：V1.0.0
 * 作者/修改者：戚林伟
 * 完成日期：2025-12-10
 *
 * (4) 版本历史信息
 * V1.0.0 【2025-12-10】 戚林伟 - 初始版本，完成模块核心功能开发
 **********************************************************************/

// 宏：头文件保护宏，防止重复包含
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTextEdit>
#include <QScrollBar>
#include <QDebug>
#include "nfa.h"
#include "dfa.h"
#include "lexergenerator.h"
#include "grammar.h"
#include "lr0.h"
#include "slr1.h"
#include "lr1.h"
#include "parser.h"
#include "syntaxtree.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QTableWidget;

// 规则信息结构
struct RegexRule {
    QString name;
    int tokenCode;
    bool isMultiSymbol;
    QString regex;
    NFA nfa;
    DFA dfa;
    DFA minDfa;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * 函数功能: 构造主窗口
     * 输入参数: parent - 父窗口指针
     * 返 回 值: 无
     * 调用说明: 初始化UI与内部模块
     */
    MainWindow(QWidget *parent = nullptr);
    /** 析构函数: 释放资源 */
    ~MainWindow();

private slots:
    // 第一部分
    /** 构造并展示NFA */
    void onBuildNFA();
    /** 加载Tiny语言默认规则并构建自动机 */
    void onLoadTinyRules();
    /** 清空第一部分界面与数据 */
    void onClear();
    /** 打开正则定义文件 */
    void onOpenFile();
    /** 保存正则定义文件 */
    void onSaveFile();
    /** 生成并保存词法分析器源码 */
    void onSaveLexer();
    /** 查看lex结果文件 */
    void onViewLexFile();
    
    // 第二部分 - 文法分析
    /** 打开文法文件 */
    void onOpenGrammarFile();
    /** 保存文法文件 */
    void onSaveGrammarFile();
    /** 计算并展示 First/Follow 集合 */
    void onCalculateFirstFollow();
    /** 清空第二部分文法界面与数据 */
    void onClearGrammar();
    /** 构造并展示LR(0)自动机 */
    void onBuildLR0();
    /** 分析SLR(1)并展示结果 */
    void onAnalyzeSLR1();
    /** 构造并展示LR(1)自动机与分析表 */
    void onBuildLR1();
    
    // 第二部分 - 语法分析
    /** 打开源程序文件（lex） */
    void onOpenSourceFile();
    /** 保存源程序文件（lex） */
    void onSaveSourceFile();
    /** 执行语法分析并展示步骤与语法树 */
    void onParseSource();
    /** 清空第三部分界面与数据 */
    void onClearSource();

private:
    Ui::MainWindow *ui;
    
    // 第一部分成员
    NFABuilder* nfaBuilder;
    DFABuilder* dfaBuilder;
    LexerGenerator* lexerGenerator;
    QVector<RegexRule> rules;
    QString currentFilePath;
    NFA mergedNFA;
    DFA mergedDFA;
    DFA mergedMinDFA;
    QString generatedLexerCode;
    
    // **新增：正则定义展开相关**
    QMap<QString, QString> regexDefinitions;  // 存储 name -> regex 的映射
    
    // 第二部分成员
    Grammar* grammar;
    FirstFollowCalculator* firstFollowCalc;
    LR0Builder* lr0Builder;
    LR0DFA lr0DFA;
    SLR1Analyzer* slr1Analyzer;
    SLR1AnalysisResult slr1Result;
    LR1Builder* lr1Builder;
    LR1DFA lr1DFA;
    LR1ParseTable lr1ParseTable;
    LR1Parser* lr1Parser;
    SyntaxTreeBuilder* treeBuilder;
    SyntaxTreeNode* syntaxTree;
    SyntaxTreeNode* astTree;
    QString currentGrammarFilePath;
    QString currentSourceFilePath;
    
    // 第一部分方法
    RegexRule parseRule(const QString& line);
    void displayNFAInTable(const NFA& nfa, const QString& ruleName);
    void displayDFAInTable(const DFA& dfa, QTableWidget* table);
    void setupTable(QTableWidget* table);
    QVector<TokenInfo> extractTokenInfo();
    void displayAstTree(SyntaxTreeNode* root);
    
    // 正则展开方法
    QString expandRegex(const QString& regex);
    bool isDefinitionRule(const QString& name);
    bool isBalancedParentheses(const QString& str);
    
    // 平滑滚动设置方法
    void setupSmoothScrolling();
    void setupTableSmoothScroll(QTableWidget* table);
    void setupTextEditSmoothScroll(QTextEdit* textEdit);
    
    // 第二部分方法
    void displayFirstFollowSets();
    void displayLR0DFA();
    void displaySLR1Result();
    void displayLR1DFA();
    void displayLR1ParseTable();
    void displayParseSteps(const QVector<ParseStep>& steps);
    void displaySyntaxTree(SyntaxTreeNode* root);
    QMap<int, QString> buildTokenMapping();
};

#endif // MAINWINDOW_H
