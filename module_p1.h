/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：lr1.h
 * 标识符：SCNU_CS_QLW_LR1_H_001
 * 摘要/模块功能说明：定义 LR(1) 项目、自动机与分析表的数据结构和接口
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
#ifndef LR1_H
#define LR1_H

#include "grammar.h"
#include <QString>
#include <QVector>
#include <QSet>
#include <QMap>

// LR(1)项目
struct LR1Item {
    int productionIndex;    // 产生式索引
    int dotPosition;        // 点的位置
    QString lookahead;      // 展望符
    
    bool operator==(const LR1Item& other) const {
        return productionIndex == other.productionIndex && 
               dotPosition == other.dotPosition &&
               lookahead == other.lookahead;
    }
    
    bool operator<(const LR1Item& other) const {
        if (productionIndex != other.productionIndex)
            return productionIndex < other.productionIndex;
        if (dotPosition != other.dotPosition)
            return dotPosition < other.dotPosition;
        return lookahead < other.lookahead;
    }
    
    QString toString(const Grammar& grammar) const;
};

// 哈希函数
inline uint qHash(const LR1Item& item, uint seed = 0) {
    return qHash(item.productionIndex, seed) ^ 
           qHash(item.dotPosition, seed) ^ 
           qHash(item.lookahead, seed);
}

// LR(1)项目集（状态）
struct LR1State {
    int id;
    QSet<LR1Item> items;
    QMap<QString, int> transitions;  // 符号 -> 目标状态ID
    
    bool operator==(const LR1State& other) const {
        return items == other.items;
    }
};

// LR(1)自动机
struct LR1DFA {
    int startState;
    QMap<int, LR1State> states;
    Grammar* grammar;
};

// LR(1)分析表的动作类型
enum LR1ActionType {
    LR1_SHIFT,      // 移进
    LR1_REDUCE,     // 规约
    LR1_ACCEPT,     // 接受
    LR1_ERROR       // 错误
};

// LR(1)分析表的动作
struct LR1Action {
    LR1ActionType type;
    int value;  // 对于SHIFT是目标状态，对于REDUCE是产生式索引
    
    QString toString() const {
        switch (type) {
            case LR1_SHIFT: return QString("s%1").arg(value);
            case LR1_REDUCE: return QString("r%1").arg(value);
            case LR1_ACCEPT: return "acc";
            case LR1_ERROR: return "";
        }
        return "";
    }
};

// LR(1)分析表
struct LR1ParseTable {
    QMap<QPair<int, QString>, LR1Action> action;  // ACTION[state, terminal]
    QMap<QPair<int, QString>, int> gotoTable;     // GOTO[state, nonterminal]
    QSet<QString> terminals;
    QSet<QString> nonTerminals;
};

// LR(1)自动机构造器
class LR1Builder {
public:
    /**
     * 函数功能: 构造LR1Builder
     * 输入参数: g - 文法; calc - First/Follow计算器
     * 返 回 值: 无
     * 调用说明: 保存引用以用于分析表构造
     */
    LR1Builder(Grammar& g, FirstFollowCalculator& calc);
    
    /** 构造LR(1)自动机 */
    LR1DFA build();
    
    /** 生成LR(1)分析表 */
    LR1ParseTable buildParseTable();
    
    /** 获取增广文法 */
    Grammar getAugmentedGrammar() const;
    
private:
    Grammar& originalGrammar;
    Grammar augmentedGrammar;
    FirstFollowCalculator& firstFollowCalc;
    LR1DFA lr1DFA;
    int stateCounter;
    
    /** 计算 FIRST(βa) */
    QSet<QString> computeFirstOfBetaA(const QVector<QString>& beta, const QString& a);
    
    /** 计算项目集的闭包 */
    QSet<LR1Item> closure(const QSet<LR1Item>& items);
    
    /** 计算 GOTO 函数 */
    QSet<LR1Item> gotoSet(const QSet<LR1Item>& items, const QString& symbol);
    
    /** 获取新状态ID */
    int getNewStateId();
    
    /** 创建增广文法 */
    void createAugmentedGrammar();
    
    /** 查找已存在的状态 */
    int findState(const QSet<LR1Item>& items, const QMap<int, LR1State>& states);
};

#endif // LR1_H
