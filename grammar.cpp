/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：grammar.cpp
 * 标识符：SCNU_CS_QLW_GRAMMAR_CPP_001
 * 摘要/模块功能说明：实现文法解析与 First/Follow 集合计算
 *
 * (3) 当前版本与作者信息
 * 当前版本号：V1.0.0
 * 作者/修改者：戚林伟
 * 完成日期：2025-12-10
 *
 * (4) 版本历史信息
 * V1.0.0 【2025-12-10】 戚林伟 - 初始版本，完成模块核心功能开发
 **********************************************************************/

#include "grammar.h"
#include <QDebug>
#include <QRegularExpression>

Grammar::Grammar() {}

bool Grammar::parseFromText(const QString& text, QString& errorMsg) {
    productions.clear();
    nonTerminals.clear();
    terminals.clear();
    startSymbol.clear();
    
    QStringList lines = text.split('\n', Qt::SkipEmptyParts);
    
    if (lines.isEmpty()) {
        errorMsg = "文法为空";
        return false;
    }
    
    for (const QString& line : lines) {
        QString trimmedLine = line.trimmed();
        
        // 跳过注释和空行
        if (trimmedLine.isEmpty() || trimmedLine.startsWith("//") || trimmedLine.startsWith("#")) {
            continue;
        }
        
        // 解析产生式: A -> α | β | γ
        QStringList parts = trimmedLine.split("->");
        if (parts.size() != 2) {
            errorMsg = "产生式格式错误: " + trimmedLine;
            return false;
        }
        
        QString leftPart = parts[0].trimmed();
        QString rightPart = parts[1].trimmed();
        
        // 第一个产生式的左部作为起始符号
        if (startSymbol.isEmpty()) {
            startSymbol = leftPart;
        }
        
        nonTerminals.insert(leftPart);
        
        // 按 | 分割多个候选式
        QStringList alternatives = rightPart.split('|');
        
        for (const QString& alternative : alternatives) {
            Production prod;
            prod.left = leftPart;
            
            QString altTrimmed = alternative.trimmed();
            
            // 处理空串 (使用 # 或 ε 或 epsilon)
            if (altTrimmed == "#" || altTrimmed == "ε" || altTrimmed == "epsilon" || altTrimmed.isEmpty()) {
                prod.right.append("ε");
            } else {
                // 按空格分割符号
                QStringList symbols = altTrimmed.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
                for (const QString& symbol : symbols) {
                    // 将 # 转换为 ε
                    if (symbol == "#") {
                        prod.right.append("ε");
                    } else {
                        prod.right.append(symbol);
                    }
                }
            }
            
            productions.append(prod);
        }
    }
    
    if (productions.isEmpty()) {
        errorMsg = "没有有效的产生式";
        return false;
    }
    
    // 分析符号
    analyzeSymbols();
    
    qDebug() << "文法解析成功:";
    qDebug() << "起始符号:" << startSymbol;
    qDebug() << "非终结符:" << nonTerminals;
    qDebug() << "终结符:" << terminals;
    qDebug() << "产生式数量:" << productions.size();
    
    return true;
}

void Grammar::analyzeSymbols() {
    // 收集所有出现的符号
    QSet<QString> allSymbols;
    
    for (const Production& prod : productions) {
        for (const QString& symbol : prod.right) {
            if (symbol != "ε") {
                allSymbols.insert(symbol);
            }
        }
    }
    
    // 不在非终结符集合中的符号就是终结符
    for (const QString& symbol : allSymbols) {
        if (!nonTerminals.contains(symbol)) {
            terminals.insert(symbol);
        }
    }
}

QSet<QString> Grammar::getNonTerminals() const {
    return nonTerminals;
}

QSet<QString> Grammar::getTerminals() const {
    return terminals;
}

QVector<Production> Grammar::getProductions() const {
    return productions;
}

QString Grammar::getStartSymbol() const {
    return startSymbol;
}

bool Grammar::isNonTerminal(const QString& symbol) const {
    return nonTerminals.contains(symbol);
}

bool Grammar::isTerminal(const QString& symbol) const {
    return terminals.contains(symbol);
}

QVector<Production> Grammar::getProductionsFor(const QString& nonTerminal) const {
    QVector<Production> result;
    for (const Production& prod : productions) {
        if (prod.left == nonTerminal) {
            result.append(prod);
        }
    }
    return result;
}

// First/Follow计算器实现
FirstFollowCalculator::FirstFollowCalculator(const Grammar& g) : grammar(g) {}

bool FirstFollowCalculator::canDeriveEpsilon(const QString& symbol) const {
    if (symbol == "ε") return true;
    if (grammar.isTerminal(symbol)) return false;
    
    // 检查First集合中是否包含ε
    return firstSets.value(symbol).contains("ε");
}

bool FirstFollowCalculator::canDeriveEpsilon(const QVector<QString>& symbols) const {
    if (symbols.isEmpty()) return true;
    
    for (const QString& symbol : symbols) {
        if (!canDeriveEpsilon(symbol)) {
            return false;
        }
    }
    return true;
}

void FirstFollowCalculator::calculateFirst() {
    firstSets.clear();
    
    // 初始化：为所有非终结符创建空的First集合
    for (const QString& nonTerminal : grammar.getNonTerminals()) {
        firstSets[nonTerminal] = QSet<QString>();
    }
    
    // 规则1: 如果X是终结符，FIRST(X) = {X}
    for (const QString& terminal : grammar.getTerminals()) {
        firstSets[terminal] = QSet<QString>{terminal};
    }
    
    // 不断迭代直到First集合不再变化
    bool changed = true;
    int iteration = 0;
    
    while (changed && iteration < 100) {
        changed = false;
        iteration++;
        
        for (const Production& prod : grammar.getProductions()) {
            int oldSize = firstSets[prod.left].size();
            
            // 规则2: 如果有产生式 X -> ε，将ε加入FIRST(X)
            if (prod.right.size() == 1 && prod.right[0] == "ε") {
                firstSets[prod.left].insert("ε");
            }
            // 规则3: 对于产生式 X -> Y1 Y2 ... Yk
            else {
                bool allDeriveEpsilon = true;
                
                for (int i = 0; i < prod.right.size(); i++) {
                    QString Yi = prod.right[i];
                    
                    // 步骤A/B/C: 将FIRST(Yi)中的非ε元素加入FIRST(X)
                    if (grammar.isTerminal(Yi)) {
                        firstSets[prod.left].insert(Yi);
                        allDeriveEpsilon = false;
                        break;
                    } else if (grammar.isNonTerminal(Yi)) {
                        // 添加FIRST(Yi)中除ε外的所有元素
                        for (const QString& symbol : firstSets[Yi]) {
                            if (symbol != "ε") {
                                firstSets[prod.left].insert(symbol);
                            }
                        }
                        
                        // 如果Yi不能推导出ε，停止
                        if (!firstSets[Yi].contains("ε")) {
                            allDeriveEpsilon = false;
                            break;
                        }
                    }
                }
                
                // 步骤D: 如果Y1到Yk都能推导出ε，将ε加入FIRST(X)
                if (allDeriveEpsilon) {
                    firstSets[prod.left].insert("ε");
                }
            }
            
            if (firstSets[prod.left].size() != oldSize) {
                changed = true;
            }
        }
    }
    
    qDebug() << "First集合计算完成，迭代次数:" << iteration;
    for (const QString& nt : grammar.getNonTerminals()) {
        qDebug() << "FIRST(" << nt << ") =" << firstSets[nt];
    }
}

void FirstFollowCalculator::calculateFollow() {
    followSets.clear();
    
    // 初始化：为所有非终结符创建空的Follow集合
    for (const QString& nonTerminal : grammar.getNonTerminals()) {
        followSets[nonTerminal] = QSet<QString>();
    }
    
    // 规则1: 将$加入FOLLOW(S)，其中S是开始符号
    followSets[grammar.getStartSymbol()].insert("$");
    
    // 不断迭代直到Follow集合不再变化
    bool changed = true;
    int iteration = 0;
    
    while (changed && iteration < 100) {
        changed = false;
        iteration++;
        
        for (const Production& prod : grammar.getProductions()) {
            // 对于产生式 A -> α B β
            for (int i = 0; i < prod.right.size(); i++) {
                QString B = prod.right[i];
                
                // 只处理非终结符
                if (!grammar.isNonTerminal(B)) {
                    continue;
                }
                
                int oldSize = followSets[B].size();
                
                // 构造β (B后面的符号串)
                QVector<QString> beta;
                for (int j = i + 1; j < prod.right.size(); j++) {
                    beta.append(prod.right[j]);
                }
                
                if (beta.isEmpty()) {
                    // 规则3a: A -> αB (B是最后一个符号)
                    // 将FOLLOW(A)加入FOLLOW(B)
                    followSets[B].unite(followSets[prod.left]);
                } else {
                    // 规则2: A -> αBβ
                    // 将FIRST(β)中除ε外的元素加入FOLLOW(B)
                    QSet<QString> firstBeta = getFirstOfString(beta);
                    
                    for (const QString& symbol : firstBeta) {
                        if (symbol != "ε") {
                            followSets[B].insert(symbol);
                        }
                    }
                    
                    // 规则3b: 如果β能推导出ε
                    if (firstBeta.contains("ε")) {
                        // 将FOLLOW(A)加入FOLLOW(B)
                        followSets[B].unite(followSets[prod.left]);
                    }
                }
                
                if (followSets[B].size() != oldSize) {
                    changed = true;
                }
            }
        }
    }
    
    qDebug() << "Follow集合计算完成，迭代次数:" << iteration;
    for (const QString& nt : grammar.getNonTerminals()) {
        qDebug() << "FOLLOW(" << nt << ") =" << followSets[nt];
    }
}

QSet<QString> FirstFollowCalculator::getFirst(const QString& nonTerminal) const {
    return firstSets.value(nonTerminal);
}

QSet<QString> FirstFollowCalculator::getFirstOfString(const QVector<QString>& symbols) const {
    QSet<QString> result;
    
    if (symbols.isEmpty()) {
        result.insert("ε");
        return result;
    }
    
    bool allDeriveEpsilon = true;
    
    for (int i = 0; i < symbols.size(); i++) {
        QString symbol = symbols[i];
        
        if (grammar.isTerminal(symbol)) {
            // 终结符直接加入
            result.insert(symbol);
            allDeriveEpsilon = false;
            break;
        } else if (grammar.isNonTerminal(symbol)) {
            // 添加FIRST(symbol)中除ε外的元素
            QSet<QString> firstSymbol = firstSets.value(symbol);
            for (const QString& first : firstSymbol) {
                if (first != "ε") {
                    result.insert(first);
                }
            }
            
            // 如果symbol不能推导出ε，停止
            if (!firstSymbol.contains("ε")) {
                allDeriveEpsilon = false;
                break;
            }
        }
    }
    
    // 如果所有符号都能推导出ε，将ε加入结果
    if (allDeriveEpsilon) {
        result.insert("ε");
    }
    
    return result;
}

QSet<QString> FirstFollowCalculator::getFollow(const QString& nonTerminal) const {
    return followSets.value(nonTerminal);
}

QMap<QString, QSet<QString>> FirstFollowCalculator::getAllFirst() const {
    return firstSets;
}

QMap<QString, QSet<QString>> FirstFollowCalculator::getAllFollow() const {
    return followSets;
}
