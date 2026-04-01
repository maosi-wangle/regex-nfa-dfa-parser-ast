/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：parser.h
 * 标识符：SCNU_CS_QLW_PARSER_H_001
 * 摘要/模块功能说明：定义 LR(1) 语法分析器相关类型与接口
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
#ifndef PARSER_H
#define PARSER_H

#include "lr1.h"
#include <QString>
#include <QVector>
#include <QMap>
#include <QRegularExpression>

// 词法Token（从lex文件读取）
struct LexToken {
    QString lexeme;     // 词素
    int tokenCode;      // Token编码
    QString tokenName;  // Token名称（可选）
};

// 语法分析步骤
struct ParseStep {
    int stepNumber;         // 步骤号
    QString stack;          // 分析栈
    QString symbols;        // 符号栈
    QString input;          // 剩余输入
    QString action;         // 动作
    QString production;     // 使用的产生式（规约时）
};

// 语法分析器
class LR1Parser {
public:
    /**
     * 函数功能: 构造 LR1 语法分析器
     * 输入参数: table - LR(1) 分析表; grammar - 文法
     * 返 回 值: 无
     * 调用说明: 保存引用用于分析过程
     */
    LR1Parser(const LR1ParseTable& table, const Grammar& grammar);
    
    /** 设置Token映射（编码 -> 文法符号） */
    void setTokenMapping(const QMap<int, QString>& mapping);
    
    /**
     * 函数功能: 解析lex文件内容
     * 输入参数: lexContent - 文本内容
     * 返 回 值: 词法Token序列
     * 调用说明: 每行格式为: 词素 空格 编码
     */
    QVector<LexToken> parseLexFile(const QString& lexContent);
    
    /**
     * 函数功能: 执行 LR(1) 语法分析
     * 输入参数: tokens - 词法Token序列
     * 返 回 值: 分析步骤列表
     * 调用说明: 自底向上分析，包含移进/规约/接受
     */
    QVector<ParseStep> parse(const QVector<LexToken>& tokens);
    
    /** 获取错误信息 */
    QString getErrorMessage() const;
    
private:
    const LR1ParseTable& parseTable;
    const Grammar& grammar;
    QMap<int, QString> tokenMapping;  // Token编码 -> 文法符号
    QString errorMessage;
    
    // 将Token转换为文法符号
    QString tokenToSymbol(const LexToken& token);
    
    // 获取产生式字符串
    QString getProductionString(int prodIndex);
};

#endif // PARSER_H
