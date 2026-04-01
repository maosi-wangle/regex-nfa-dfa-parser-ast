/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：lr0.h
 * 标识符：SCNU_CS_QLW_LR0_H_001
 * 摘要/模块功能说明：定义 LR(0) 项目、状态与自动机的数据结构和接口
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
#ifndef LR0_H
#define LR0_H

#include "grammar.h"
#include <QString>
#include <QVector>
#include <QSet>
#include <QMap>

// LR(0)项目
struct LR0Item {
    int productionIndex;    // 产生式索引
    int dotPosition;        // 点的位置
    
    bool operator==(const LR0Item& other) const {
        return productionIndex == other.productionIndex && 
               dotPosition == other.dotPosition;
    }
    
    bool operator<(const LR0Item& other) const {
        if (productionIndex != other.productionIndex)
            return productionIndex < other.productionIndex;
        return dotPosition < other.dotPosition;
    }
    
    QString toString(const Grammar& grammar) const;
};

// 哈希函数
inline uint qHash(const LR0Item& item, uint seed = 0) {
    return qHash(item.productionIndex, seed) ^ qHash(item.dotPosition);
}

// LR(0)项目集（状态）
struct LR0State {
    int id;
    QSet<LR0Item> items;
    QMap<QString, int> transitions;  // 符号 -> 目标状态ID
    
    bool operator==(const LR0State& other) const {
        return items == other.items;
    }
};

// LR(0)自动机
struct LR0DFA {
    int startState;
    QMap<int, LR0State> states;
    Grammar* grammar;
};

// LR(0)自动机构造器
class LR0Builder {
public:
    /**
     * 函数功能: 构造LR0Builder
     * 输入参数: g - 文法引用
     * 返 回 值: 无
     * 调用说明: 保存原始文法用于构造增广文法
     */
    LR0Builder(Grammar& g);
    
    /**
     * 函数功能: 构造LR(0)自动机
     * 输入参数: 无
     * 返 回 值: LR0DFA 自动机
     * 调用说明: 计算闭包与GOTO, 生成状态集
     */
    LR0DFA build();
    
    /** 获取增广文法 */
    Grammar getAugmentedGrammar() const;
    
private:
    Grammar& originalGrammar;
    Grammar augmentedGrammar;
    int stateCounter;
    
    /** 计算项目集的闭包 */
    QSet<LR0Item> closure(const QSet<LR0Item>& items);
    
    /** 计算GOTO函数 */
    QSet<LR0Item> gotoSet(const QSet<LR0Item>& items, const QString& symbol);
    
    /** 获取新状态ID */
    int getNewStateId();
    
    /** 创建增广文法 */
    void createAugmentedGrammar();
    
    /** 查找已存在的状态 */
    int findState(const QSet<LR0Item>& items, const QMap<int, LR0State>& states);
};

#endif // LR0_H
