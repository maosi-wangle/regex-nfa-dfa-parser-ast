/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：lexergenerator.h
 * 标识符：SCNU_CS_QLW_LEXERGEN_H_001
 * 摘要/模块功能说明：定义词法分析器生成器的数据结构与接口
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
#ifndef LEXERGENERATOR_H
#define LEXERGENERATOR_H

#include <QString>
#include <QVector>
#include <QMap>
#include "dfa.h"

// Token信息
struct TokenInfo {
    QString name;           // Token名称 (如 _IF, _SYMBOLS)
    int baseCode;           // 基础编码
    bool isMultiSymbol;     // 是否是多符号类型
    QVector<QString> symbols; // 如果是多符号，存储各个符号
};

// 注释配置
struct CommentConfig {
    bool hasCStyleSingleLine;   // 是否有 // 注释
    bool hasCStyleMultiLine;    // 是否有 /* */ 注释
    bool hasTinyStyleBrace;     // 是否有 {...} 注释
};

// 词法分析器生成器
class LexerGenerator {
public:
    /**
     * 函数功能: 构造词法分析器生成器
     * 输入参数: 无
     * 返 回 值: 无
     * 调用说明: 初始化内部状态
     */
    LexerGenerator();
    
    /**
     * 函数功能: 从DFA与Token信息生成词法分析器源代码
     * 输入参数: dfa - 最小化DFA; tokens - Token定义
     * 返 回 值: C++源代码字符串
     * 调用说明: 返回完整可编译的lexer.cpp内容
     */
    QString generateLexer(const DFA& dfa, const QVector<TokenInfo>& tokens);
    
private:
    /** 生成DFA状态转换表的C++代码 */
    QString generateTransitionTable(const DFA& dfa);
    
    /** 生成Token识别代码（只包含辅助函数） */
    QString generateTokenRecognition(const QVector<TokenInfo>& tokens);
    
    /** 生成DFA状态机代码（Switch-Case） */
    QString generateStateMachine(const DFA& dfa, const CommentConfig& commentCfg);
    
    /** 生成主函数 */
    QString generateMainFunction();
    
    /** 辅助函数：生成文件头 */
    QString generateHeader();
    
    /** 辅助函数：将字符转换为可打印形式 */
    QString charToString(QChar c);
    
    /** 辅助函数：检测注释配置 */
    CommentConfig detectCommentConfig(const QVector<TokenInfo>& tokens);
    
    /** 生成注释跳过代码 */
    QString generateCommentSkipCode(const CommentConfig& commentCfg);
};

#endif // LEXERGENERATOR_H
