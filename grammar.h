/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：grammar.h
 * 标识符：SCNU_CS_QLW_GRAMMAR_H_001
 * 摘要/模块功能说明：定义文法与 First/Follow 计算相关的数据结构与接口
 *
 * (3) 当前版本与作者信息
 * 当前版本号：V1.0.0
 * 作者/修改者：戚林伟
 * 完成日期：2025-12-10
 *
 * (4) 版本历史信息
 * V1.0.0 【2025-12-10】 戚林伟 - 初始版本，完成模块核心功能开发
 **********************************************************************/

#ifndef GRAMMAR_H
#define GRAMMAR_H

#include <QString>
#include <QVector>
#include <QSet>
#include <QMap>

// 产生式结构
struct Production {
    QString left;              // 左部非终结符
    QVector<QString> right;    // 右部符号序列
    
    QString toString() const {
        QString result = left + " -> ";
        if (right.isEmpty() || (right.size() == 1 && right[0] == "ε")) {
            result += "ε";
        } else {
            result += QStringList(right.toList()).join(" ");
        }
        return result;
    }
};

// 文法类
class Grammar {
public:
    Grammar();
    
    // 从文本解析文法
    bool parseFromText(const QString& text, QString& errorMsg);
    
    // 获取所有非终结符
    QSet<QString> getNonTerminals() const;
    
    // 获取所有终结符
    QSet<QString> getTerminals() const;
    
    // 获取所有产生式
    QVector<Production> getProductions() const;
    
    // 获取起始符号
    QString getStartSymbol() const;
    
    // 判断是否为非终结符
    bool isNonTerminal(const QString& symbol) const;
    
    // 判断是否为终结符
    bool isTerminal(const QString& symbol) const;
    
    // 获取某个非终结符的所有产生式
    QVector<Production> getProductionsFor(const QString& nonTerminal) const;
    
private:
    QVector<Production> productions;
    QSet<QString> nonTerminals;
    QSet<QString> terminals;
    QString startSymbol;
    
    // 辅助函数：判断符号类型
    void analyzeSymbols();
};

// First和Follow集合计算器
class FirstFollowCalculator {
public:
    FirstFollowCalculator(const Grammar& grammar);
    
    // 计算所有非终结符的First集合
    void calculateFirst();
    
    // 计算所有非终结符的Follow集合
    void calculateFollow();
    
    // 获取某个非终结符的First集合
    QSet<QString> getFirst(const QString& nonTerminal) const;
    
    // 获取某个符号串的First集合
    QSet<QString> getFirstOfString(const QVector<QString>& symbols) const;
    
    // 获取某个非终结符的Follow集合
    QSet<QString> getFollow(const QString& nonTerminal) const;
    
    // 获取所有First集合
    QMap<QString, QSet<QString>> getAllFirst() const;
    
    // 获取所有Follow集合
    QMap<QString, QSet<QString>> getAllFollow() const;
    
private:
    const Grammar& grammar;
    QMap<QString, QSet<QString>> firstSets;
    QMap<QString, QSet<QString>> followSets;
    
    // 辅助函数：判断符号能否推导出空串
    bool canDeriveEpsilon(const QString& symbol) const;
    bool canDeriveEpsilon(const QVector<QString>& symbols) const;
};

#endif // GRAMMAR_H
