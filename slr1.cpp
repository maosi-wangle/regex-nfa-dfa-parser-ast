/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：slr1.cpp
 * 标识符：SCNU_CS_QLW_SLR1_CPP_001
 * 摘要/模块功能说明：实现 SLR(1) 冲突分析与结果生成
 *
 * (3) 当前版本与作者信息
 * 当前版本号：V1.0.0
 * 作者/修改者：戚林伟
 * 完成日期：2025-12-10
 *
 * (4) 版本历史信息
 * V1.0.0 【2025-12-10】 戚林伟 - 初始版本，完成模块核心功能开发
 **********************************************************************/

#include "slr1.h"
#include <QDebug>

/**
 * 函数功能: 构造 SLR(1) 分析器
 * 输入参数: g - 文法; dfa - LR(0) 自动机; calc - First/Follow 计算器
 * 返 回 值: 无
 * 调用说明: 保存引用用于后续冲突检查与结果生成
 */
SLR1Analyzer::SLR1Analyzer(const Grammar& g, const LR0DFA& dfa, FirstFollowCalculator& calc)
    : grammar(g), lr0DFA(dfa), firstFollowCalc(calc) {}

/**
 * 函数功能: 判断 LR(0) 项目是否为规约项目
 * 输入参数: item - 待判断项目
 * 返 回 值: true 表示点在最右端且非增广产生式; 否则为 false
 * 调用说明: 用于分类状态中的项目以进行冲突检查
 */
bool SLR1Analyzer::isReduceItem(const LR0Item& item) const {
    QVector<Production> prods = lr0DFA.grammar->getProductions();
    if (item.productionIndex >= prods.size()) return false;
    
    const Production& prod = prods[item.productionIndex];
    // 点在最右边，且不是增广产生式的接受项目
    return item.dotPosition >= prod.right.size() && item.productionIndex != 0;
}

/**
 * 函数功能: 获取 LR(0) 项目对应的产生式
 * 输入参数: item - 项目
 * 返 回 值: 对应产生式; 若索引越界返回空产生式对象
 * 调用说明: 冲突描述与 FOLLOW 计算需要产生式左部
 */
Production SLR1Analyzer::getProduction(const LR0Item& item) const {
    QVector<Production> prods = lr0DFA.grammar->getProductions();
    if (item.productionIndex < prods.size()) {
        return prods[item.productionIndex];
    }
    return Production();
}

/**
 * 函数功能: 格式化冲突信息为可读文本
 * 输入参数: conflict - 冲突结构体
 * 返 回 值: 文本描述（包含类型、说明与细节）
 * 调用说明: 用于生成结果摘要与日志输出
 */
QString SLR1Analyzer::formatConflict(const SLR1Conflict& conflict) const {
    QString result = QString("状态 I%1: %2\n").arg(conflict.stateId).arg(conflict.conflictType);
    result += conflict.description + "\n";
    for (const QString& detail : conflict.details) {
        result += "  • " + detail + "\n";
    }
    return result;
}

/**
 * 函数功能: 检查移进-规约冲突
 * 输入参数: stateId - 状态编号; item - 规约项目; shiftSymbols - 可移进的终结符集合
 *          result - 分析结果（引用，可能被追加冲突）
 * 返 回 值: 无
 * 调用说明: FOLLOW(左部) 与移进符号求交集，非空即为冲突
 */
void SLR1Analyzer::checkShiftReduceConflict(int stateId, const LR0Item& item,
                                             const QSet<QString>& shiftSymbols,
                                             SLR1AnalysisResult& result) {
    Production prod = getProduction(item);
    QSet<QString> followSet = firstFollowCalc.getFollow(prod.left);
    
    // 检查Follow集合与移进符号的交集
    QSet<QString> intersection = followSet;
    intersection.intersect(shiftSymbols);
    
    if (!intersection.isEmpty()) {
        SLR1Conflict conflict;
        conflict.stateId = stateId;
        conflict.conflictType = "移进-规约冲突 (Shift-Reduce Conflict)";
        
        QString prodStr = prod.left + " -> ";
        if (prod.right.isEmpty() || (prod.right.size() == 1 && prod.right[0] == "ε")) {
            prodStr += "ε";
        } else {
            prodStr += QStringList(prod.right.toList()).join(" ");
        }
        
        conflict.description = QString("规约项目 [%1] 与移进操作冲突").arg(prodStr);
        
        for (const QString& symbol : intersection) {
            QString detail = QString("符号 '%1': 可以移进，也可以按 %2 规约")
                .arg(symbol).arg(prodStr);
            conflict.details.append(detail);
        }
        
        QList<QString> followList = followSet.values();
        std::sort(followList.begin(), followList.end());
        conflict.details.append(QString("FOLLOW(%1) = { %2 }")
            .arg(prod.left)
            .arg(QStringList(followList).join(", ")));
        
        result.conflicts.append(conflict);
        result.isSLR1 = false;
        
        qDebug() << "发现移进-规约冲突:" << stateId << prodStr << intersection;
    }
}

/**
 * 函数功能: 检查规约-规约冲突
 * 输入参数: stateId - 状态编号; reduceItems - 规约项目列表
 *          result - 分析结果（引用，可能被追加冲突）
 * 返 回 值: 无
 * 调用说明: 比较任意两规约项目的 FOLLOW 集合是否有交集
 */
void SLR1Analyzer::checkReduceReduceConflict(int stateId,
                                              const QVector<LR0Item>& reduceItems,
                                              SLR1AnalysisResult& result) {
    if (reduceItems.size() < 2) return;
    
    // 检查任意两个规约项目的Follow集合是否有交集
    for (int i = 0; i < reduceItems.size(); i++) {
        for (int j = i + 1; j < reduceItems.size(); j++) {
            Production prod1 = getProduction(reduceItems[i]);
            Production prod2 = getProduction(reduceItems[j]);
            
            QSet<QString> follow1 = firstFollowCalc.getFollow(prod1.left);
            QSet<QString> follow2 = firstFollowCalc.getFollow(prod2.left);
            
            QSet<QString> intersection = follow1;
            intersection.intersect(follow2);
            
            if (!intersection.isEmpty()) {
                SLR1Conflict conflict;
                conflict.stateId = stateId;
                conflict.conflictType = "规约-规约冲突 (Reduce-Reduce Conflict)";
                
    QString prod1Str = prod1.left + " -> " + 
        (prod1.right.isEmpty() ? QString("ε") : QStringList(prod1.right.toList()).join(" "));
    QString prod2Str = prod2.left + " -> " + 
        (prod2.right.isEmpty() ? QString("ε") : QStringList(prod2.right.toList()).join(" "));
                
                conflict.description = QString("两个规约项目的Follow集合有交集");
                conflict.details.append(QString("规约项目1: [%1]").arg(prod1Str));
                conflict.details.append(QString("规约项目2: [%1]").arg(prod2Str));
                
                QList<QString> intersectionList = intersection.values();
                std::sort(intersectionList.begin(), intersectionList.end());
                for (const QString& symbol : intersectionList) {
                    QString detail = QString("符号 '%1': 可以按两个不同产生式规约").arg(symbol);
                    conflict.details.append(detail);
                }
                
                QList<QString> follow1List = follow1.values();
                std::sort(follow1List.begin(), follow1List.end());
    conflict.details.append(QString("FOLLOW(%1) = { %2 }")
        .arg(prod1.left)
        .arg(QStringList(follow1List).join(", ")));
                
                QList<QString> follow2List = follow2.values();
                std::sort(follow2List.begin(), follow2List.end());
    conflict.details.append(QString("FOLLOW(%1) = { %2 }")
        .arg(prod2.left)
        .arg(QStringList(follow2List).join(", ")));
                
                result.conflicts.append(conflict);
                result.isSLR1 = false;
                
                qDebug() << "发现规约-规约冲突:" << stateId << intersection;
            }
        }
    }
}

/**
 * 函数功能: 检查单个状态的冲突
 * 输入参数: stateId - 状态编号; state - 状态对象
 *          result - 分析结果（引用，可能被追加冲突）
 * 返 回 值: 无
 * 调用说明: 分类项目为规约与移进，并分别执行两类冲突检测
 */
void SLR1Analyzer::checkStateConflicts(int stateId, const LR0State& state, 
                                       SLR1AnalysisResult& result) {
    QVector<LR0Item> reduceItems;
    QSet<QString> shiftSymbols;
    
    // 分类项目
    for (const LR0Item& item : state.items) {
        if (isReduceItem(item)) {
            reduceItems.append(item);
        } else {
            // 移进项目
            QVector<Production> prods = lr0DFA.grammar->getProductions();
            if (item.productionIndex < prods.size()) {
                const Production& prod = prods[item.productionIndex];
                if (item.dotPosition < prod.right.size()) {
                    shiftSymbols.insert(prod.right[item.dotPosition]);
                }
            }
        }
    }
    
    // 检查移进-规约冲突
    for (const LR0Item& item : reduceItems) {
        checkShiftReduceConflict(stateId, item, shiftSymbols, result);
    }
    
    // 检查规约-规约冲突
    if (reduceItems.size() > 1) {
        checkReduceReduceConflict(stateId, reduceItems, result);
    }
}

/**
 * 函数功能: 运行 SLR(1) 分析流程
 * 输入参数: 无
 * 返 回 值: SLR(1) 分析结果（是否为 SLR(1)、冲突列表与摘要）
 * 调用说明: 遍历 LR(0) 自动机的所有状态并汇总冲突
 */
SLR1AnalysisResult SLR1Analyzer::analyze() {
    SLR1AnalysisResult result;
    result.isSLR1 = true;
    
    qDebug() << "=== 开始SLR(1)分析 ===";
    
    // 检查每个状态
    for (auto it = lr0DFA.states.begin(); it != lr0DFA.states.end(); ++it) {
        int stateId = it.key();
        const LR0State& state = it.value();
        
        checkStateConflicts(stateId, state, result);
    }
    
    // 生成摘要
    if (result.isSLR1) {
        result.summary = "该文法为 SLR(1) 文法\n\n";
        result.summary += "✓ 所有状态都没有冲突\n";
        result.summary += QString("✓ 共检查了 %1 个状态\n").arg(lr0DFA.states.size());
        result.summary += "✓ 可以构造 SLR(1) 分析表";
        
        qDebug() << "SLR(1)分析结果: 是SLR(1)文法";
    } else {
        result.summary = "该文法不是 SLR(1) 文法\n\n";
        result.summary += QString("✗ 发现 %1 个冲突\n\n").arg(result.conflicts.size());
        result.summary += "冲突详情:\n";
        
        for (int i = 0; i < result.conflicts.size(); i++) {
            result.summary += QString("冲突 %1:\n").arg(i + 1);
            result.summary += formatConflict(result.conflicts[i]);
            result.summary += "\n";
        }
        
        qDebug() << "SLR(1)分析结果: 不是SLR(1)文法，冲突数:" << result.conflicts.size();
    }
    
    qDebug() << "SLR(1)分析完成";
    
    return result;
}
