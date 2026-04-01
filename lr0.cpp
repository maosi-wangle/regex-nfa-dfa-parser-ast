/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：lr0.cpp
 * 标识符：SCNU_CS_QLW_LR0_CPP_001
 * 摘要/模块功能说明：实现 LR(0) 项目集规范族构造与状态转换图生成
 *
 * (3) 当前版本与作者信息
 * 当前版本号：V1.0.0
 * 作者/修改者：戚林伟
 * 完成日期：2025-12-10
 *
 * (4) 版本历史信息
 * V1.0.0 【2025-12-10】 戚林伟 - 初始版本，完成模块核心功能开发
 **********************************************************************/

#include "lr0.h"
#include <QQueue>
#include <QDebug>

QString LR0Item::toString(const Grammar& grammar) const {
    QVector<Production> prods = grammar.getProductions();
    if (productionIndex < 0 || productionIndex >= prods.size()) {
        return "Invalid item";
    }
    
    const Production& prod = prods[productionIndex];
    QString result = prod.left + " -> ";
    
    for (int i = 0; i < prod.right.size(); i++) {
        if (i == dotPosition) {
            result += "· ";
        }
        result += prod.right[i] + " ";
    }
    
    if (dotPosition == prod.right.size()) {
        result += "·";
    }
    
    return result.trimmed();
}

LR0Builder::LR0Builder(Grammar& g) 
    : originalGrammar(g), stateCounter(0) {
    createAugmentedGrammar();
}

void LR0Builder::createAugmentedGrammar() {
    // 创建增广文法: S' -> S
    augmentedGrammar = originalGrammar;
    
    QString newStart = originalGrammar.getStartSymbol() + "'";
    
    Production augProd;
    augProd.left = newStart;
    augProd.right.append(originalGrammar.getStartSymbol());
    
    // 将增广产生式插入到最前面
    QVector<Production> prods = augmentedGrammar.getProductions();
    prods.prepend(augProd);
    
    // 重新设置产生式
    QString errorMsg;
    QString grammarText;
    grammarText += newStart + " -> " + originalGrammar.getStartSymbol() + "\n";
    
    for (const Production& prod : originalGrammar.getProductions()) {
        grammarText += prod.toString() + "\n";
    }
    
    augmentedGrammar.parseFromText(grammarText, errorMsg);
    
    qDebug() << "增广文法创建完成，起始符号:" << augmentedGrammar.getStartSymbol();
}

Grammar LR0Builder::getAugmentedGrammar() const {
    return augmentedGrammar;
}

int LR0Builder::getNewStateId() {
    return stateCounter++;
}

QSet<LR0Item> LR0Builder::closure(const QSet<LR0Item>& items) {
    QSet<LR0Item> result = items;
    bool changed = true;
    
    QVector<Production> prods = augmentedGrammar.getProductions();
    
    while (changed) {
        changed = false;
        QSet<LR0Item> newItems;
        
        for (const LR0Item& item : result) {
            if (item.productionIndex >= prods.size()) continue;
            
            const Production& prod = prods[item.productionIndex];
            
            // 如果点在最右边，跳过
            if (item.dotPosition >= prod.right.size()) continue;
            
            QString nextSymbol = prod.right[item.dotPosition];
            
            // 如果点后面是非终结符
            if (augmentedGrammar.isNonTerminal(nextSymbol)) {
                // 找出所有以这个非终结符为左部的产生式
                for (int i = 0; i < prods.size(); i++) {
                    if (prods[i].left == nextSymbol) {
                        LR0Item newItem;
                        newItem.productionIndex = i;
                        newItem.dotPosition = 0;
                        
                        if (!result.contains(newItem)) {
                            newItems.insert(newItem);
                            changed = true;
                        }
                    }
                }
            }
        }
        
        result.unite(newItems);
    }
    
    return result;
}

QSet<LR0Item> LR0Builder::gotoSet(const QSet<LR0Item>& items, const QString& symbol) {
    QSet<LR0Item> result;
    QVector<Production> prods = augmentedGrammar.getProductions();
    
    for (const LR0Item& item : items) {
        if (item.productionIndex >= prods.size()) continue;
        
        const Production& prod = prods[item.productionIndex];
        
        // 如果点不在最右边，且点后面的符号是给定的symbol
        if (item.dotPosition < prod.right.size() && 
            prod.right[item.dotPosition] == symbol) {
            
            LR0Item newItem;
            newItem.productionIndex = item.productionIndex;
            newItem.dotPosition = item.dotPosition + 1;
            result.insert(newItem);
        }
    }
    
    return closure(result);
}

int LR0Builder::findState(const QSet<LR0Item>& items, const QMap<int, LR0State>& states) {
    for (auto it = states.begin(); it != states.end(); ++it) {
        if (it.value().items == items) {
            return it.key();
        }
    }
    return -1;
}

LR0DFA LR0Builder::build() {
    stateCounter = 0;
    LR0DFA dfa;
    dfa.grammar = &augmentedGrammar;
    
    // 初始项目集: S' -> ·S
    LR0Item initialItem;
    initialItem.productionIndex = 0;  // 增广产生式是第一个
    initialItem.dotPosition = 0;
    
    QSet<LR0Item> initialItems;
    initialItems.insert(initialItem);
    
    // 计算初始项目集的闭包
    QSet<LR0Item> initialClosure = closure(initialItems);
    
    // 创建初始状态
    LR0State startState;
    startState.id = getNewStateId();
    startState.items = initialClosure;
    
    dfa.startState = startState.id;
    dfa.states[startState.id] = startState;
    
    // 工作队列
    QQueue<int> workQueue;
    workQueue.enqueue(startState.id);
    
    // 收集所有符号（终结符和非终结符）
    QSet<QString> symbols = augmentedGrammar.getNonTerminals();
    symbols.unite(augmentedGrammar.getTerminals());
    
    qDebug() << "开始构造LR(0)自动机";
    qDebug() << "初始状态包含" << initialClosure.size() << "个项目";
    
    while (!workQueue.isEmpty()) {
        int currentId = workQueue.dequeue();
        LR0State& currentState = dfa.states[currentId];
        
        qDebug() << "处理状态" << currentId << "，项目数:" << currentState.items.size();
        
        // 对每个符号计算GOTO
        for (const QString& symbol : symbols) {
            QSet<LR0Item> gotoItems = gotoSet(currentState.items, symbol);
            
            if (gotoItems.isEmpty()) continue;
            
            // 检查是否已经存在这个项目集
            int existingId = findState(gotoItems, dfa.states);
            
            if (existingId != -1) {
                // 已存在，只需添加转换
                currentState.transitions[symbol] = existingId;
                dfa.states[currentId] = currentState;
            } else {
                // 创建新状态
                LR0State newState;
                newState.id = getNewStateId();
                newState.items = gotoItems;
                
                currentState.transitions[symbol] = newState.id;
                dfa.states[currentId] = currentState;
                dfa.states[newState.id] = newState;
                
                workQueue.enqueue(newState.id);
                
                qDebug() << "创建新状态" << newState.id << "，通过符号" << symbol;
            }
        }
    }
    
    qDebug() << "LR(0)自动机构造完成，共" << dfa.states.size() << "个状态";
    
    return dfa;
}
