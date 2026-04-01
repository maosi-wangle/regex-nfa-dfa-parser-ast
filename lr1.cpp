/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：lr1.cpp
 * 标识符：SCNU_CS_QLW_LR1_CPP_001
 * 摘要/模块功能说明：实现 LR(1) 项目集规范族与分析表构造
 *
 * (3) 当前版本与作者信息
 * 当前版本号：V1.0.0
 * 作者/修改者：戚林伟
 * 完成日期：2025-12-10
 *
 * (4) 版本历史信息
 * V1.0.0 【2025-12-10】 戚林伟 - 初始版本，完成模块核心功能开发
 **********************************************************************/

#include "lr1.h"
#include <QQueue>
#include <QDebug>
#include <algorithm>

QString LR1Item::toString(const Grammar& grammar) const {
    QVector<Production> prods = grammar.getProductions();
    if (productionIndex < 0 || productionIndex >= prods.size()) {
        return "Invalid item";
    }
    
    const Production& prod = prods[productionIndex];
    QString result = "[" + prod.left + " -> ";
    
    for (int i = 0; i < prod.right.size(); i++) {
        if (i == dotPosition) {
            result += "· ";
        }
        result += prod.right[i] + " ";
    }
    
    if (dotPosition == prod.right.size()) {
        result += "·";
    }
    
    result = result.trimmed() + ", " + lookahead + "]";
    return result;
}

LR1Builder::LR1Builder(Grammar& g, FirstFollowCalculator& calc) 
    : originalGrammar(g), firstFollowCalc(calc), stateCounter(0) {
    createAugmentedGrammar();
}

void LR1Builder::createAugmentedGrammar() {
    augmentedGrammar = originalGrammar;
    
    QString newStart = originalGrammar.getStartSymbol() + "'";
    
    Production augProd;
    augProd.left = newStart;
    augProd.right.append(originalGrammar.getStartSymbol());
    
    QString errorMsg;
    QString grammarText;
    grammarText += newStart + " -> " + originalGrammar.getStartSymbol() + "\n";
    
    for (const Production& prod : originalGrammar.getProductions()) {
        grammarText += prod.toString() + "\n";
    }
    
    augmentedGrammar.parseFromText(grammarText, errorMsg);
    
    qDebug() << "LR(1): 增广文法创建完成，起始符号:" << augmentedGrammar.getStartSymbol();
}

Grammar LR1Builder::getAugmentedGrammar() const {
    return augmentedGrammar;
}

int LR1Builder::getNewStateId() {
    return stateCounter++;
}

QSet<QString> LR1Builder::computeFirstOfBetaA(const QVector<QString>& beta, const QString& a) {
    QSet<QString> result;
    
    if (beta.isEmpty()) {
        result.insert(a);
        return result;
    }
    
    // 计算FIRST(β)
    QSet<QString> firstBeta = firstFollowCalc.getFirstOfString(beta);
    
    // 如果β能推导出ε，则需要加入a
    if (firstBeta.contains("ε")) {
        firstBeta.remove("ε");
        firstBeta.insert(a);
    }
    
    return firstBeta;
}

QSet<LR1Item> LR1Builder::closure(const QSet<LR1Item>& items) {
    QSet<LR1Item> result = items;
    bool changed = true;
    
    QVector<Production> prods = augmentedGrammar.getProductions();
    
    qDebug() << "\n=== 开始计算闭包 ===";
    qDebug() << "初始项目集大小:" << items.size();
    for (const LR1Item& item : items) {
        qDebug() << "  初始项目:" << item.toString(augmentedGrammar);
    }
    
    while (changed) {
        changed = false;
        QSet<LR1Item> newItems;
        
        // 将items转换为有序列表，确保遍历顺序一致
        QList<LR1Item> orderedItems = result.values();
        std::sort(orderedItems.begin(), orderedItems.end());
        
        for (const LR1Item& item : orderedItems) {
            if (item.productionIndex >= prods.size()) continue;
            
            const Production& prod = prods[item.productionIndex];
            
            // **关键修复1：正确处理空产生式**
            // 如果产生式右部是空串（ε或#），点只能在位置0
            bool isEmptyProduction = (prod.right.size() == 1 && 
                                     (prod.right[0] == "ε" || prod.right[0] == "#" || prod.right[0] == "epsilon"));
            
            if (isEmptyProduction) {
                // 空产生式的点始终在位置0（即最右边）
                continue;
            }
            
            // 如果点在最右边，跳过
            if (item.dotPosition >= prod.right.size()) continue;
            
            QString nextSymbol = prod.right[item.dotPosition];
            
            // 如果点后面是非终结符
            if (augmentedGrammar.isNonTerminal(nextSymbol)) {
                // **关键修复2：正确构造β和计算FIRST(βa)**
                QVector<QString> beta;
                for (int j = item.dotPosition + 1; j < prod.right.size(); j++) {
                    beta.append(prod.right[j]);
                }
                
                // 计算FIRST(βa)
                QSet<QString> firstBetaA = computeFirstOfBetaA(beta, item.lookahead);
                
                // 调试输出
                bool isKeySymbol = (nextSymbol == "local-definitions" || 
                                   nextSymbol == "statement-list" ||
                                   nextSymbol == "compound-stmt");
                
                if (isKeySymbol) {
                    qDebug() << "\n【闭包展开】";
                    qDebug() << "  当前项目:" << item.toString(augmentedGrammar);
                    qDebug() << "  展开符号:" << nextSymbol;
                    qDebug() << "  β(后续符号):" << (beta.isEmpty() ? "空" : QStringList(beta.toList()).join(" "));
                    qDebug() << "  原展望符:" << item.lookahead;
                    qDebug() << "  计算FIRST(β+a):" << firstBetaA;
                }
                
                // 将展望符转换为有序列表
                QList<QString> orderedLookaheads = firstBetaA.values();
                std::sort(orderedLookaheads.begin(), orderedLookaheads.end());
                
                // **关键修复3：找出所有以这个非终结符为左部的产生式（包括空产生式）**
                for (int i = 0; i < prods.size(); i++) {
                    if (prods[i].left == nextSymbol) {
                        // 检查是否是空产生式
                        bool isThisEmptyProd = (prods[i].right.size() == 1 && 
                                               (prods[i].right[0] == "ε" || 
                                                prods[i].right[0] == "#" || 
                                                prods[i].right[0] == "epsilon"));
                        
                        // 为每个展望符创建新项目
                        for (const QString& lookahead : orderedLookaheads) {
                            LR1Item newItem;
                            newItem.productionIndex = i;
                            newItem.dotPosition = 0;
                            newItem.lookahead = lookahead;
                            
                            if (!result.contains(newItem)) {
                                newItems.insert(newItem);
                                changed = true;
                                
                                if (isKeySymbol || isThisEmptyProd) {
                                    QString prodStr = prods[i].toString();
                                    if (isThisEmptyProd) {
                                        prodStr = prods[i].left + " -> #";
                                    }
                                    qDebug() << "    -> 新增项目[" << i << "]:" 
                                             << newItem.toString(augmentedGrammar)
                                             << (isThisEmptyProd ? " 【空产生式】" : "");
                                }
                            }
                        }
                    }
                }
            }
        }
        
        result.unite(newItems);
        
        if (changed && !newItems.isEmpty()) {
            qDebug() << "  本轮新增" << newItems.size() << "个项目";
        }
    }
    
    qDebug() << "闭包计算完成，最终包含" << result.size() << "个项目\n";
    
    return result;
}

QSet<LR1Item> LR1Builder::gotoSet(const QSet<LR1Item>& items, const QString& symbol) {
    QSet<LR1Item> result;
    QVector<Production> prods = augmentedGrammar.getProductions();
    
    // 将items转换为有序列表
    QList<LR1Item> orderedItems = items.values();
    std::sort(orderedItems.begin(), orderedItems.end());
    
    for (const LR1Item& item : orderedItems) {
        if (item.productionIndex >= prods.size()) continue;
        
        const Production& prod = prods[item.productionIndex];
        
        // 如果点不在最右边，且点后面的符号是给定的symbol
        if (item.dotPosition < prod.right.size() && 
            prod.right[item.dotPosition] == symbol) {
            
            LR1Item newItem;
            newItem.productionIndex = item.productionIndex;
            newItem.dotPosition = item.dotPosition + 1;
            newItem.lookahead = item.lookahead;
            result.insert(newItem);
        }
    }
    
    return closure(result);
}

int LR1Builder::findState(const QSet<LR1Item>& items, const QMap<int, LR1State>& states) {
    for (auto it = states.begin(); it != states.end(); ++it) {
        if (it.value().items == items) {
            return it.key();
        }
    }
    return -1;
}

LR1DFA LR1Builder::build() {
    stateCounter = 0;
    lr1DFA.grammar = &augmentedGrammar;
    lr1DFA.states.clear();
    
    // 初始项目集: [S' -> ·S, $]
    LR1Item initialItem;
    initialItem.productionIndex = 0;
    initialItem.dotPosition = 0;
    initialItem.lookahead = "$";
    
    QSet<LR1Item> initialItems;
    initialItems.insert(initialItem);
    
    // 计算初始项目集的闭包
    QSet<LR1Item> initialClosure = closure(initialItems);
    
    // 创建初始状态
    LR1State startState;
    startState.id = getNewStateId();
    startState.items = initialClosure;
    
    lr1DFA.startState = startState.id;
    lr1DFA.states[startState.id] = startState;
    
    // 工作队列
    QQueue<int> workQueue;
    workQueue.enqueue(startState.id);
    
    // 收集所有符号并排序
    QSet<QString> symbolsSet = augmentedGrammar.getNonTerminals();
    symbolsSet.unite(augmentedGrammar.getTerminals());
    QList<QString> symbols = symbolsSet.values();
    std::sort(symbols.begin(), symbols.end());
    
    qDebug() << "\n=== 开始构造LR(1)自动机 ===";
    qDebug() << "初始状态包含" << initialClosure.size() << "个项目";
    
    while (!workQueue.isEmpty()) {
        int currentId = workQueue.dequeue();
        LR1State& currentState = lr1DFA.states[currentId];
        
        bool isKeyState = (currentId == 28 || currentId == 23);
        if (isKeyState) {
            qDebug() << "\n处理【关键状态" << currentId << "】，项目数:" << currentState.items.size();
            qDebug() << "项目列表:";
            QList<LR1Item> items = currentState.items.values();
            std::sort(items.begin(), items.end());
            for (const LR1Item& item : items) {
                qDebug() << "  " << item.toString(augmentedGrammar);
            }
        }
        
        // 对每个符号计算GOTO
        for (const QString& symbol : symbols) {
            QSet<LR1Item> gotoItems = gotoSet(currentState.items, symbol);
            
            if (gotoItems.isEmpty()) continue;
            
            if (isKeyState && (symbol == "{" || symbol == "int" || symbol == "local-definitions")) {
                qDebug() << "  GOTO[" << currentId << ", \"" << symbol << "\"] 生成" << gotoItems.size() << "个项目";
            }
            
            // 检查是否已经存在这个项目集
            int existingId = findState(gotoItems, lr1DFA.states);
            
            if (existingId != -1) {
                currentState.transitions[symbol] = existingId;
                lr1DFA.states[currentId] = currentState;
            } else {
                LR1State newState;
                newState.id = getNewStateId();
                newState.items = gotoItems;
                
                currentState.transitions[symbol] = newState.id;
                lr1DFA.states[currentId] = currentState;
                lr1DFA.states[newState.id] = newState;
                
                workQueue.enqueue(newState.id);
                
                if (currentId == 23 && symbol == "{") {
                    qDebug() << "  创建新状态" << newState.id << "（这就是状态28）";
                    qDebug() << "  状态28的项目:";
                    QList<LR1Item> items = newState.items.values();
                    std::sort(items.begin(), items.end());
                    for (const LR1Item& item : items) {
                        qDebug() << "    " << item.toString(augmentedGrammar);
                    }
                }
            }
        }
    }
    
    qDebug() << "\nLR(1)自动机构造完成，共" << lr1DFA.states.size() << "个状态";
    
    return lr1DFA;
}

LR1ParseTable LR1Builder::buildParseTable() {
    LR1ParseTable table;
    
    // 收集终结符和非终结符并排序
    QSet<QString> terminalsSet = augmentedGrammar.getTerminals();
    terminalsSet.insert("$");
    table.terminals = terminalsSet;
    
    table.nonTerminals = augmentedGrammar.getNonTerminals();
    
    QVector<Production> prods = augmentedGrammar.getProductions();
    
    qDebug() << "\n=== 构建LR(1)分析表 ===";
    qDebug() << "增广文法产生式列表:";
    for (int i = 0; i < prods.size(); i++) {
        QString prodStr = prods[i].toString();
        bool isEmpty = (prods[i].right.size() == 1 && 
                       (prods[i].right[0] == "ε" || prods[i].right[0] == "#"));
        if (isEmpty) {
            prodStr = prods[i].left + " -> #";
        }
        qDebug() << "  [" << i << "]" << prodStr << (isEmpty ? " 【空产生式】" : "");
    }
    
    // 按状态ID排序遍历所有状态
    QList<int> stateIds = lr1DFA.states.keys();
    std::sort(stateIds.begin(), stateIds.end());
    
    for (int stateId : stateIds) {
        const LR1State& state = lr1DFA.states[stateId];
        
        // 特别关注状态28
        if (stateId == 28) {
            qDebug() << "\n=== 【状态28】ACTION/GOTO表生成 ===";
            qDebug() << "项目集:";
            QList<LR1Item> items = state.items.values();
            std::sort(items.begin(), items.end());
            for (const LR1Item& item : items) {
                qDebug() << "  " << item.toString(augmentedGrammar);
                if (item.productionIndex < prods.size()) {
                    const Production& prod = prods[item.productionIndex];
                    bool isEmpty = (prod.right.size() == 1 && 
                                   (prod.right[0] == "ε" || prod.right[0] == "#"));
                    if (item.dotPosition >= prod.right.size() || isEmpty) {
                        qDebug() << "    -> 规约项目，展望符:" << item.lookahead;
                    }
                }
            }
        }
        
        // 将items转换为有序列表
        QList<LR1Item> orderedItems = state.items.values();
        std::sort(orderedItems.begin(), orderedItems.end());
        
        // 处理每个项目
        for (const LR1Item& item : orderedItems) {
            if (item.productionIndex >= prods.size()) continue;
            
            const Production& prod = prods[item.productionIndex];
            
            // 检查是否是空产生式
            bool isEmptyProduction = (prod.right.size() == 1 && 
                                     (prod.right[0] == "ε" || prod.right[0] == "#"));
            
            if (isEmptyProduction || item.dotPosition >= prod.right.size()) {
                // 规约项目（包括空产生式）
                if (item.productionIndex == 0) {
                    // 接受项目
                    LR1Action action;
                    action.type = LR1_ACCEPT;
                    action.value = 0;
                    table.action[qMakePair(stateId, QString("$"))] = action;
                } else {
                    // 普通规约项目
                    LR1Action action;
                    action.type = LR1_REDUCE;
                    action.value = item.productionIndex;
                    
                    auto actionKey = qMakePair(stateId, item.lookahead);
                    
                    // 检查冲突
                    if (table.action.contains(actionKey)) {
                        LR1Action existingAction = table.action[actionKey];
                        qDebug() << "警告：状态" << stateId << "符号\"" << item.lookahead << "\"冲突！";
                        qDebug() << "  现有:" << existingAction.toString();
                        qDebug() << "  新的: REDUCE" << item.productionIndex;
                    }
                    
                    table.action[actionKey] = action;
                    
                    if (stateId == 28) {
                        QString prodStr = isEmptyProduction ? (prod.left + " -> #") : prod.toString();
                        qDebug() << "  设置ACTION[28, \"" << item.lookahead 
                                 << "\"] = REDUCE" << item.productionIndex 
                                 << "(" << prodStr << ")";
                    }
                }
            } else {
                // 移进项目
                QString nextSymbol = prod.right[item.dotPosition];
                
                if (augmentedGrammar.isTerminal(nextSymbol)) {
                    if (state.transitions.contains(nextSymbol)) {
                        int targetState = state.transitions[nextSymbol];
                        LR1Action action;
                        action.type = LR1_SHIFT;
                        action.value = targetState;
                        table.action[qMakePair(stateId, nextSymbol)] = action;
                        
                        if (stateId == 28) {
                            qDebug() << "  设置ACTION[28, \"" << nextSymbol 
                                     << "\"] = SHIFT" << targetState;
                        }
                    }
                }
            }
        }
        
        // 填GOTO表
        QList<QString> transSymbols = state.transitions.keys();
        std::sort(transSymbols.begin(), transSymbols.end());
        
        for (const QString& symbol : transSymbols) {
            int targetState = state.transitions[symbol];
            
            if (augmentedGrammar.isNonTerminal(symbol)) {
                table.gotoTable[qMakePair(stateId, symbol)] = targetState;
                
                if (stateId == 28) {
                    qDebug() << "  设置GOTO[28, \"" << symbol << "\"] =" << targetState;
                }
            }
        }
        
        if (stateId == 28) {
            qDebug() << "=== 状态28表生成完成 ===\n";
        }
    }
    
    // 验证状态28
    qDebug() << "\n=== 验证状态28 ===";
    qDebug() << "状态28的所有ACTION表项:";
    int count28 = 0;
    for (auto it = table.action.begin(); it != table.action.end(); ++it) {
        if (it.key().first == 28) {
            qDebug() << "  ACTION[28, \"" << it.key().second << "\"] =" << it.value().toString();
            count28++;
        }
    }
    if (count28 == 0) {
        qDebug() << "  【错误】状态28没有任何ACTION表项！";
    }
    
    qDebug() << "\nLR(1)分析表构造完成";
    qDebug() << "ACTION表项数量:" << table.action.size();
    qDebug() << "GOTO表项数量:" << table.gotoTable.size();
    
    return table;
}
