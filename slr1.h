/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：slr1.h
 * 标识符：SCNU_CS_QLW_SLR1_H_001
 * 摘要/模块功能说明：定义 SLR(1) 分析相关类型与接口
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
#ifndef SLR1_H
#define SLR1_H

#include "grammar.h"
#include "lr0.h"
#include <QString>
#include <QVector>
#include <QSet>
#include <QMap>

// SLR(1)冲突信息
struct SLR1Conflict {
    int stateId;                    // 发生冲突的状态
    QString conflictType;           // 冲突类型: "shift-reduce" 或 "reduce-reduce"
    QString description;            // 详细描述
    QVector<QString> details;       // 冲突详细信息
};

// SLR(1)分析结果
struct SLR1AnalysisResult {
    bool isSLR1;                    // 是否为SLR(1)文法
    QVector<SLR1Conflict> conflicts; // 冲突列表
    QString summary;                // 结果摘要
};

// SLR(1)分析器
class SLR1Analyzer {
public:
    /**
     * 函数功能: 构造SLR1分析器
     * 输入参数: g - 文法; dfa - LR(0)自动机; calc - First/Follow计算器
     * 返 回 值: 无
     * 调用说明: 引用外部结构以进行冲突分析
     */
    SLR1Analyzer(const Grammar& g, const LR0DFA& dfa, FirstFollowCalculator& calc);
    
    /** 分析文法是否为SLR(1) */
    SLR1AnalysisResult analyze();
    
private:
    const Grammar& grammar;
    const LR0DFA& lr0DFA;
    FirstFollowCalculator& firstFollowCalc;
    
    /** 检查单个状态的冲突 */
    void checkStateConflicts(int stateId, const LR0State& state, SLR1AnalysisResult& result);
    
    /** 检查移进-规约冲突 */
    void checkShiftReduceConflict(int stateId, const LR0Item& item, 
                                   const QSet<QString>& shiftSymbols,
                                   SLR1AnalysisResult& result);
    
    /** 检查规约-规约冲突 */
    void checkReduceReduceConflict(int stateId, 
                                    const QVector<LR0Item>& reduceItems,
                                    SLR1AnalysisResult& result);
    
    /** 判断项目是否为规约项目 */
    bool isReduceItem(const LR0Item& item) const;
    
    /** 获取项目对应的产生式 */
    Production getProduction(const LR0Item& item) const;
    
    /** 格式化冲突描述 */
    QString formatConflict(const SLR1Conflict& conflict) const;
};

#endif // SLR1_H
