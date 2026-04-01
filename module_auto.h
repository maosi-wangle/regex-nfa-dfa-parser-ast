/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：dfa.h
 * 标识符：SCNU_CS_QLW_DFA_H_001
 * 摘要/模块功能说明：定义DFA数据结构与构造器接口，支持最小化与展示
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
#ifndef DFA_H
#define DFA_H

#include "nfa.h"
#include <QString>
#include <QVector>
#include <QMap>
#include <QSet>

// DFA状态
struct DFAState {
    int id;
    QSet<int> nfaStates;           // 对应的NFA状态集合
    bool isAccepting;
    QMap<QChar, int> transitions;  // 字符转换 (确定性)
};

// DFA结构
struct DFA {
    int startState;
    QSet<int> acceptStates;
    QMap<int, DFAState> states;
    QSet<QChar> alphabet;          // 字母表
};

// DFA构造器类
class DFABuilder {
public:
    /**
     * 函数功能: 构造DFABuilder对象
     * 输入参数: 无
     * 返 回 值: 无
     * 调用说明: 初始化内部状态计数器
     */
    DFABuilder();
    
    /**
     * 函数功能: 从NFA构造DFA (子集构造法)
     * 输入参数: nfa - 非确定自动机
     * 返 回 值: 构造得到的DFA
     * 调用说明: 计算ε闭包与move, 并构造确定状态集合
     */
    DFA buildFromNFA(const NFA& nfa);
    
    /**
     * 函数功能: 最小化DFA
     * 输入参数: dfa - 待最小化的自动机
     * 返 回 值: 最小化后的自动机
     * 调用说明: 使用分割法/等价类划分
     */
    DFA minimizeDFA(const DFA& dfa);
    
    /**
     * 函数功能: 获取DFA状态转换表的字符串表示
     * 输入参数: dfa - 自动机
     * 返 回 值: 可读表格字符串
     * 调用说明: 用于调试与展示
     */
    QString getDFATableString(const DFA& dfa);
    
private:
    int stateCounter;
    
    // 辅助方法
    QSet<int> epsilonClosure(const QSet<int>& states, const NFA& nfa);
    QSet<int> move(const QSet<int>& states, QChar symbol, const NFA& nfa);
    int getNewStateId();
    
    // 最小化DFA辅助方法
    QVector<QSet<int>> partitionDFA(const DFA& dfa);
    bool areEquivalent(int state1, int state2, const QVector<QSet<int>>& partition, const DFA& dfa);
    int findPartition(int state, const QVector<QSet<int>>& partition);
};

#endif // DFA_H
