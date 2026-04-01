/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：syntaxtree.h
 * 标识符：SCNU_CS_QLW_SYNTAXTREE_H_001
 * 摘要/模块功能说明：定义语法树节点与构造器的数据结构和接口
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
#ifndef SYNTAXTREE_H
#define SYNTAXTREE_H

#include <QString>
#include <QVector>
#include <QTreeWidget>
#include "parser.h"
#include "grammar.h"

// 语法树节点类型
enum SyntaxNodeType {
    NODE_PROGRAM,       // 程序根节点
    NODE_STATEMENT,     // 语句节点
    NODE_IF,            // if语句
    NODE_REPEAT,        // repeat语句
    NODE_ASSIGN,        // 赋值语句
    NODE_READ,          // read语句
    NODE_WRITE,         // write语句
    NODE_EXPRESSION,    // 表达式
    NODE_OPERATOR,      // 运算符
    NODE_IDENTIFIER,    // 标识符
    NODE_CONSTANT,      // 常量
    NODE_NONTERMINAL,   // 一般非终结符
    NODE_TERMINAL       // 终结符
};

// 语法树节点
class SyntaxTreeNode {
public:
    SyntaxNodeType type;
    QString label;              // 节点标签
    QString value;              // 节点值（对于id和const）
    QVector<SyntaxTreeNode*> children;
    
    /**
     * 函数功能: 创建语法树节点
     * 输入参数: t - 节点类型; lbl - 标签; val - 值
     * 返 回 值: 无
     * 调用说明: 非局部节点请确保在析构前释放
     */
    SyntaxTreeNode(SyntaxNodeType t, const QString& lbl, const QString& val = "");
    /** 析构函数: 释放子节点资源（如有） */
    ~SyntaxTreeNode();
    
    // 添加子节点
    /** 添加子节点 */
    void addChild(SyntaxTreeNode* child);
    
    // 转换为文本形式（用于调试）
    /** 转换为文本形式（用于调试） */
    QString toText(int indent = 0) const;
    
    // 获取显示文本
    /** 获取显示文本 */
    QString getDisplayText() const;
};

// 语法树构建器
class SyntaxTreeBuilder {
public:
    /**
     * 函数功能: 构造语法树构建器
     * 输入参数: g - 文法
     * 返 回 值: 无
     * 调用说明: 用于根据规约步骤构建树
     */
    SyntaxTreeBuilder(const Grammar& g);
    
    // 从语法分析步骤构建语法树
    /**
     * 函数功能: 根据分析步骤与Token构建语法树
     * 输入参数: steps - 规约步骤; tokens - 词法Token
     * 返 回 值: 语法树根节点
     * 调用说明: 返回所有权归调用者管理
     */
    SyntaxTreeNode* buildFromParseSteps(const QVector<ParseStep>& steps, 
                                         const QVector<LexToken>& tokens);

    SyntaxTreeNode* buildAstFromParseTree(SyntaxTreeNode* root);
    
    // 在TreeWidget中显示语法树
    /** 在TreeWidget中显示语法树 */
    void displayInTreeWidget(QTreeWidget* treeWidget, SyntaxTreeNode* root);
    
private:
    const Grammar& grammar;
    
    // 语义栈，用于构建树
    QVector<SyntaxTreeNode*> semanticStack;
    
    // 根据产生式和符号构建节点
    SyntaxTreeNode* buildNodeFromProduction(const Production& prod, 
                                             QVector<SyntaxTreeNode*>& childNodes);
    
    // 识别节点类型
    SyntaxNodeType identifyNodeType(const QString& symbol, bool isTerminal);
    
    // 优化语法树（去除不必要的中间节点）
    SyntaxTreeNode* optimizeTree(SyntaxTreeNode* node);
    
    // 递归添加树节点到TreeWidget
    void addTreeItem(QTreeWidgetItem* parent, SyntaxTreeNode* node);
    
    // 判断是否应该优化掉这个节点
    bool shouldOptimize(SyntaxTreeNode* node);

    SyntaxTreeNode* buildExpressionAst(SyntaxTreeNode* node);
};

#endif // SYNTAXTREE_H
