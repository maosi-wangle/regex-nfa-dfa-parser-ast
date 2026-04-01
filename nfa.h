/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：nfa.h
 * 标识符：SCNU_CS_QLW_NFA_H_001
 * 摘要/模块功能说明：定义NFA数据结构与构造器接口，支持正则到自动机转换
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
#ifndef NFA_H
#define NFA_H

#include <QString>
#include <QVector>
#include <QMap>
#include <QSet>

// NFA状态
struct NFAState {
    int id;
    bool isAccepting;
    QMap<QChar, QSet<int>> transitions; // 字符转换
    QSet<int> epsilonTransitions;       // ε转换
};

// NFA结构
struct NFA {
    int startState;
    int acceptState;
    QMap<int, NFAState> states;
};

// NFA构造器类
class NFABuilder {
public:
    /**
     * 函数功能: 构造NFABuilder对象
     * 输入参数: 无
     * 返 回 值: 无
     * 调用说明: 初始化内部状态计数器
     */
    NFABuilder();
    
    /**
     * 函数功能: 从正则表达式构造NFA
     * 输入参数: regex - 正则表达式
     * 返 回 值: 构造得到的NFA
     * 调用说明: 支持字符、连接、选择、闭包等运算
     */
    NFA buildFromRegex(const QString& regex);
    
    /**
     * 函数功能: 合并多个NFA为统一NFA
     * 输入参数: nfas - 多个NFA列表
     * 返 回 值: 合并后的NFA
     * 调用说明: 通过超级起始状态连接各NFA
     */
    NFA mergeMultipleNFAs(const QVector<NFA>& nfas);
    
    /**
     * 函数功能: 获取NFA的表格字符串表示
     * 输入参数: nfa - NFA对象
     * 返 回 值: 可读的表格字符串
     * 调用说明: 用于调试和展示
     */
    QString getNFATableString(const NFA& nfa);
    
private:
    int stateCounter;
    
    // 基本NFA构造方法
    NFA createBasicNFA(QChar c);
    NFA createEpsilonNFA();
    NFA concatenate(NFA nfa1, NFA nfa2);
    NFA alternate(NFA nfa1, NFA nfa2);
    NFA kleeneStar(NFA nfa);
    NFA oneOrMore(NFA nfa);
    NFA optional(NFA nfa);
    NFA charClass(const QString& chars);
    
    // 正则表达式解析
    NFA parseExpression(const QString& regex, int& pos);
    NFA parseTerm(const QString& regex, int& pos);
    NFA parseFactor(const QString& regex, int& pos);
    NFA parseAtom(const QString& regex, int& pos);
    NFA parseCharClass(const QString& regex, int& pos);
    
    // 辅助方法
    int getNewStateId();
    void mergeNFA(NFA& target, const NFA& source);
};

#endif // NFA_H
