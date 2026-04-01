/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：dfa.cpp
 * 标识符：SCNU_CS_QLW_DFA_CPP_001
 * 摘要/模块功能说明：实现DFA构造与最小化，提供状态转换表展示
 *
 * (3) 当前版本与作者信息
 * 当前版本号：V1.0.0
 * 作者/修改者：戚林伟
 * 完成日期：2025-12-10
 *
 * (4) 版本历史信息
 * V1.0.0 【2025-12-10】 戚林伟 - 初始版本，完成模块核心功能开发
 **********************************************************************/

#include "dfa.h"
#include <algorithm>
#include <QQueue>
#include <QDebug>

/******************************************************************************
 * 函数名称: DFABuilder::DFABuilder
 * 函数功能: DFABuilder类的构造函数,初始化状态计数器
 * 输入参数: 无
 * 输出参数: 无
 * 返 回 值: 无
 * 调用说明: 创建DFABuilder对象时自动调用
 ******************************************************************************/
DFABuilder::DFABuilder() : stateCounter(0) {}

/******************************************************************************
 * 函数名称: DFABuilder::getNewStateId
 * 函数功能: 获取一个新的状态ID,用于DFA状态编号
 * 输入参数: 无
 * 输出参数: 无
 * 返 回 值: int - 新分配的状态ID
 * 调用说明: 每次调用返回递增的状态编号,确保状态ID的唯一性
 ******************************************************************************/
int DFABuilder::getNewStateId() {
    return stateCounter++;
}

/******************************************************************************
 * 函数名称: DFABuilder::epsilonClosure
 * 函数功能: 计算给定NFA状态集合的ε闭包
 * 输入参数: states - NFA状态ID集合
 *          nfa - 待分析的NFA自动机
 * 输出参数: 无
 * 返 回 值: QSet<int> - ε闭包状态集合
 * 调用说明: 使用BFS算法遍历所有可通过ε转换到达的状态
 ******************************************************************************/
QSet<int> DFABuilder::epsilonClosure(const QSet<int>& states, const NFA& nfa) {
    QSet<int> closure = states;  // 闭包初始化为输入状态集合
    QQueue<int> queue;           // BFS工作队列
    
    // 将所有初始状态加入队列
    for (int state : states) {
        queue.enqueue(state);
    }
    
    // BFS遍历所有ε转换可达的状态
    while (!queue.isEmpty()) {
        int current = queue.dequeue();
        
        // 检查当前状态是否存在于NFA中
        if (nfa.states.contains(current)) {
            const NFAState& nfaState = nfa.states[current];
            
            // 遍历当前状态的所有ε转换目标
            for (int epsTarget : nfaState.epsilonTransitions) {
                // 如果目标状态未在闭包中,添加并加入队列继续探索
                if (!closure.contains(epsTarget)) {
                    closure.insert(epsTarget);
                    queue.enqueue(epsTarget);
                }
            }
        }
    }
    
    return closure;
}

/******************************************************************************
 * 函数名称: DFABuilder::move
 * 函数功能: 计算状态集合经过某个符号转换后可到达的状态集合
 * 输入参数: states - 当前状态集合
 *          symbol - 输入符号
 *          nfa - NFA自动机
 * 输出参数: 无
 * 返 回 值: QSet<int> - move操作结果状态集合
 * 调用说明: 用于子集构造法中计算状态转换
 ******************************************************************************/
QSet<int> DFABuilder::move(const QSet<int>& states, QChar symbol, const NFA& nfa) {
    QSet<int> result;
    
    // 遍历输入状态集合中的每个状态
    for (int state : states) {
        if (nfa.states.contains(state)) {
            const NFAState& nfaState = nfa.states[state];
            
            // 如果该状态有对应符号的转换,将目标状态加入结果集
            if (nfaState.transitions.contains(symbol)) {
                result.unite(nfaState.transitions[symbol]);
            }
        }
    }
    
    return result;
}

/******************************************************************************
 * 函数名称: DFABuilder::buildFromNFA
 * 函数功能: 使用子集构造法将NFA转换为等价的DFA
 * 输入参数: nfa - 待转换的NFA自动机
 * 输出参数: 无
 * 返 回 值: DFA - 构造得到的DFA自动机
 * 调用说明: 这是NFA到DFA转换的核心算法,使用BFS遍历所有可能的状态子集
 *          时间复杂度O(2^n),其中n为NFA状态数
 ******************************************************************************/
DFA DFABuilder::buildFromNFA(const NFA& nfa) {
    stateCounter = 0;  // 重置状态计数器
    DFA dfa;
    
    // 收集NFA的所有输入符号作为DFA的字母表
    for (const NFAState& state : nfa.states) {
        for (auto it = state.transitions.begin(); it != state.transitions.end(); ++it) {
            dfa.alphabet.insert(it.key());
        }
    }
    
    // 构造DFA的初始状态:NFA起始状态的ε闭包
    QSet<int> startClosure = epsilonClosure(QSet<int>{nfa.startState}, nfa);
    
    DFAState startState;
    startState.id = getNewStateId();
    startState.nfaStates = startClosure;
    // 如果闭包包含NFA的接受状态,则DFA的初始状态也是接受状态
    startState.isAccepting = startClosure.contains(nfa.acceptState);
    
    dfa.startState = startState.id;
    if (startState.isAccepting) {
        dfa.acceptStates.insert(startState.id);
    }
    dfa.states[startState.id] = startState;
    
    // 工作队列和状态映射,使用QString作为状态集合的唯一标识
    QQueue<int> workQueue;
    QMap<QString, int> stateSetToId;  // 状态集合字符串 -> DFA状态ID的映射
    
    // Lambda函数:将状态集合转换为排序后的字符串表示
    auto setToString = [](const QSet<int>& s) -> QString {
        QList<int> list = s.values();
        std::sort(list.begin(), list.end());
        QStringList strList;
        for (int i : list) {
            strList << QString::number(i);
        }
        return "{" + strList.join(",") + "}";
    };
    
    workQueue.enqueue(startState.id);
    stateSetToId[setToString(startClosure)] = startState.id;
    
    // 子集构造主循环:BFS遍历所有可达的状态子集
    while (!workQueue.isEmpty()) {
        int currentId = workQueue.dequeue();
        DFAState& currentState = dfa.states[currentId];
        
        // 对DFA字母表中的每个输入符号计算转换
        for (QChar symbol : dfa.alphabet) {
            // move操作:找出经过symbol可到达的NFA状态集合
            QSet<int> moveResult = move(currentState.nfaStates, symbol, nfa);
            // 计算move结果的ε闭包
            QSet<int> nextClosure = epsilonClosure(moveResult, nfa);
            
            // 如果闭包为空,跳过该转换
            if (nextClosure.isEmpty()) {
                continue;
            }
            
            QString nextKey = setToString(nextClosure);
            int nextId;
            
            // 检查该状态集合是否已经存在
            if (stateSetToId.contains(nextKey)) {
                // 已存在,直接使用现有ID
                nextId = stateSetToId[nextKey];
            } else {
                // 新状态集合,创建新的DFA状态
                DFAState newState;
                newState.id = getNewStateId();
                newState.nfaStates = nextClosure;
                newState.isAccepting = nextClosure.contains(nfa.acceptState);
                
                nextId = newState.id;
                if (newState.isAccepting) {
                    dfa.acceptStates.insert(nextId);
                }
                dfa.states[nextId] = newState;
                stateSetToId[nextKey] = nextId;
                workQueue.enqueue(nextId);  // 新状态加入工作队列
            }
            
            // 添加转换关系
            currentState.transitions[symbol] = nextId;
            dfa.states[currentId] = currentState;
        }
    }
    
    return dfa;
}

/******************************************************************************
 * 函数名称: DFABuilder::findPartition
 * 函数功能: 在分割表中查找指定状态所属的分组索引
 * 输入参数: state - 待查找的状态ID
 *          partition - 状态分割表
 * 输出参数: 无
 * 返 回 值: int - 分组索引,未找到返回-1
 * 调用说明: 用于DFA最小化过程中的状态等价性判断
 ******************************************************************************/
int DFABuilder::findPartition(int state, const QVector<QSet<int>>& partition) {
    for (int i = 0; i < partition.size(); i++) {
        if (partition[i].contains(state)) {
            return i;
        }
    }
    return -1;
}

/******************************************************************************
 * 函数名称: DFABuilder::areEquivalent
 * 函数功能: 判断两个状态在当前分割下是否等价
 * 输入参数: state1 - 第一个状态ID
 *          state2 - 第二个状态ID
 *          partition - 当前状态分割
 *          dfa - DFA自动机
 * 输出参数: 无
 * 返 回 值: bool - true表示等价,false表示不等价
 * 调用说明: 两个状态等价当且仅当它们对所有输入符号的转换目标在同一分组中
 ******************************************************************************/
bool DFABuilder::areEquivalent(int state1, int state2, const QVector<QSet<int>>& partition, const DFA& dfa) {
    const DFAState& s1 = dfa.states[state1];
    const DFAState& s2 = dfa.states[state2];
    
    // 检查所有输入符号的转换是否等价
    for (QChar symbol : dfa.alphabet) {
        int next1 = s1.transitions.value(symbol, -1);
        int next2 = s2.transitions.value(symbol, -1);
        
        // 两个状态都没有该符号的转换,继续检查下一个符号
        if (next1 == -1 && next2 == -1) continue;
        // 只有一个有转换,不等价
        if (next1 == -1 || next2 == -1) return false;
        
        // 找出转换目标所在的分组
        int part1 = findPartition(next1, partition);
        int part2 = findPartition(next2, partition);
        
        // 转换目标不在同一分组,不等价
        if (part1 != part2) return false;
    }
    
    return true;
}

/******************************************************************************
 * 函数名称: DFABuilder::minimizeDFA
 * 函数功能: 使用分割法对DFA进行最小化
 * 输入参数: dfa - 待最小化的DFA
 * 输出参数: 无
 * 返 回 值: DFA - 最小化后的DFA
 * 调用说明: 实现Hopcroft算法的变体,确保起始状态ID为0,状态编号稳定
 *          时间复杂度O(n²),其中n为DFA状态数
 ******************************************************************************/
DFA DFABuilder::minimizeDFA(const DFA& dfa) {
    if (dfa.states.isEmpty()) return dfa;
    
    // 初始分组:将状态分为接受状态和非接受状态两组
    QVector<QSet<int>> partition;
    QSet<int> accepting, nonAccepting;
    
    for (auto it = dfa.states.begin(); it != dfa.states.end(); ++it) {
        if (it.value().isAccepting) {
            accepting.insert(it.key());
        } else {
            nonAccepting.insert(it.key());
        }
    }
    
    if (!nonAccepting.isEmpty()) partition.append(nonAccepting);
    if (!accepting.isEmpty()) partition.append(accepting);
    
    // 分组细化过程:反复细分直到不能再分
    bool changed = true;
    while (changed) {
        changed = false;
        QVector<QSet<int>> newPartition;
        
        // 处理每个分组
        for (const QSet<int>& group : partition) {
            if (group.size() <= 1) {
                newPartition.append(group);
                continue;
            }
            
            QVector<QSet<int>> subgroups;
            QSet<int> remaining = group;
            
            // 将分组细分为等价类
            while (!remaining.isEmpty()) {
                // 选择最小ID作为代表元素,保证稳定性
                QList<int> remainingList = remaining.values();
                std::sort(remainingList.begin(), remainingList.end());
                int representative = remainingList.first();
                
                QSet<int> equivalentStates;
                equivalentStates.insert(representative);
                remaining.remove(representative);
                
                // 找出与代表元素等价的所有状态
                QSet<int> toRemove;
                for (int state : remaining) {
                    if (areEquivalent(representative, state, partition, dfa)) {
                        equivalentStates.insert(state);
                        toRemove.insert(state);
                    }
                }
                
                remaining.subtract(toRemove);
                subgroups.append(equivalentStates);
            }
            
            // 如果分组被细分,标记为changed
            if (subgroups.size() > 1) {
                changed = true;
            }
            newPartition.append(subgroups);
        }
        
        partition = newPartition;
    }
    
    // 构造最小化DFA
    DFA minDFA;
    minDFA.alphabet = dfa.alphabet;
    stateCounter = 0;
    
    QMap<int, int> oldToNew;  // 原DFA状态ID到新DFA状态ID的映射
    
    // 步骤1:优先处理包含起始状态的分组,确保起始状态ID为0
    int startGroupIndex = -1;
    for (int i = 0; i < partition.size(); i++) {
        if (partition[i].contains(dfa.startState)) {
            startGroupIndex = i;
            break;
        }
    }
    
    if (startGroupIndex == -1) {
        qDebug() << "错误：未找到起始状态所在的分组";
        return dfa;
    }
    
    // 处理起始状态所在的分组
    const QSet<int>& startGroup = partition[startGroupIndex];
    int startNewId = getNewStateId();  // 这将是0
    
    // 使用该组中最小的ID作为代表,确保一致性
    QList<int> startGroupList = startGroup.values();
    std::sort(startGroupList.begin(), startGroupList.end());
    int startRepresentative = startGroupList.first();
    
    // 建立旧状态到新状态的映射
    for (int oldId : startGroup) {
        oldToNew[oldId] = startNewId;
    }
    
    // 创建新的起始状态
    DFAState startState;
    startState.id = startNewId;
    startState.nfaStates = dfa.states[startRepresentative].nfaStates;
    startState.isAccepting = dfa.states[startRepresentative].isAccepting;
    
    if (startState.isAccepting) {
        minDFA.acceptStates.insert(startNewId);
    }
    
    minDFA.states[startNewId] = startState;
    minDFA.startState = startNewId;
    
    qDebug() << "最小化DFA: 起始状态分组" << startGroup << "-> 新ID" << startNewId;
    
    // 步骤2:按照状态ID顺序处理其他分组
    QVector<QPair<int, int>> groupOrder;  // (最小状态ID, 分组索引)
    for (int i = 0; i < partition.size(); i++) {
        if (i == startGroupIndex) continue;
        
        QList<int> groupList = partition[i].values();
        std::sort(groupList.begin(), groupList.end());
        int minStateId = groupList.first();
        groupOrder.append(qMakePair(minStateId, i));
    }
    
    // 按最小状态ID排序
    std::sort(groupOrder.begin(), groupOrder.end(), 
              [](const QPair<int, int>& a, const QPair<int, int>& b) {
                  return a.first < b.first;
              });
    
    // 步骤3:按排序后的顺序为其他分组分配ID
    for (const auto& pair : groupOrder) {
        int groupIndex = pair.second;
        const QSet<int>& group = partition[groupIndex];
        
        int newId = getNewStateId();
        
        // 使用组内最小的ID作为代表
        QList<int> groupList = group.values();
        std::sort(groupList.begin(), groupList.end());
        int representative = groupList.first();
        
        for (int oldId : group) {
            oldToNew[oldId] = newId;
        }
        
        DFAState newState;
        newState.id = newId;
        newState.nfaStates = dfa.states[representative].nfaStates;
        newState.isAccepting = dfa.states[representative].isAccepting;
        
        if (newState.isAccepting) {
            minDFA.acceptStates.insert(newId);
        }
        
        minDFA.states[newId] = newState;
        
        qDebug() << "最小化DFA: 分组" << group << "-> 新ID" << newId;
    }
    
    // 步骤4:构造转换关系
    QList<int> newStateIds = minDFA.states.keys();
    std::sort(newStateIds.begin(), newStateIds.end());
    
    for (int newId : newStateIds) {
        // 找到这个新状态对应的原始代表状态
        int oldRepresentative = -1;
        for (auto it = oldToNew.begin(); it != oldToNew.end(); ++it) {
            if (it.value() == newId) {
                oldRepresentative = it.key();
                break;
            }
        }
        
        if (oldRepresentative == -1) continue;
        
        const DFAState& oldState = dfa.states[oldRepresentative];
        
        // 按字母顺序构造转换
        QList<QChar> symbols = oldState.transitions.keys();
        std::sort(symbols.begin(), symbols.end());
        
        for (QChar symbol : symbols) {
            int oldTarget = oldState.transitions[symbol];
            int newTarget = oldToNew[oldTarget];
            minDFA.states[newId].transitions[symbol] = newTarget;
        }
    }
    
    qDebug() << "最小化DFA完成: 原" << dfa.states.size() 
             << "个状态 -> " << minDFA.states.size() << "个状态";
    qDebug() << "起始状态: " << minDFA.startState;
    
    return minDFA;
}

/******************************************************************************
 * 函数名称: DFABuilder::getDFATableString
 * 函数功能: 生成DFA状态转换表的文本表示
 * 输入参数: dfa - DFA自动机
 * 输出参数: 无
 * 返 回 值: QString - 格式化的表格字符串
 * 调用说明: 用于调试和显示DFA结构
 ******************************************************************************/
QString DFABuilder::getDFATableString(const DFA& dfa) {
    QString output;
    output += "DFA状态转换表\n";
    output += QString("=").repeated(80) + "\n";
    output += QString("起始状态: %1\n").arg(dfa.startState);
    
    // 列出所有接受状态
    QStringList acceptList;
    for (int state : dfa.acceptStates) {
        acceptList << QString::number(state);
    }
    output += QString("接受状态: {%1}\n\n").arg(acceptList.join(", "));
    
    output += QString("%-10s %-30s\n").arg("状态").arg("转换");
    output += QString("-").repeated(80) + "\n";
    
    // 按状态ID排序输出
    QList<int> stateIds = dfa.states.keys();
    std::sort(stateIds.begin(), stateIds.end());
    
    for (int stateId : stateIds) {
        const DFAState& state = dfa.states[stateId];
        QString stateType;
        if (stateId == dfa.startState) stateType = "[起始] ";
        if (state.isAccepting) stateType += "[接受]";
        
        output += QString("%-10d %-30s").arg(stateId).arg(stateType.trimmed());
        
        // 列出所有转换
        QStringList transitions;
        QList<QChar> symbols = state.transitions.keys();
        std::sort(symbols.begin(), symbols.end());
        
        for (QChar c : symbols) {
            int target = state.transitions[c];
            QString charStr = (c.isPrint() && c != ' ') ? QString(c) : QString("\\x%1").arg((int)c.unicode(), 2, 16, QChar('0'));
            transitions.append(QString("%1 → %2").arg(charStr).arg(target));
        }
        
        if (transitions.isEmpty()) {
            output += "无转换\n";
        } else {
            output += transitions[0] + "\n";
            for (int i = 1; i < transitions.size(); i++) {
                output += QString("%-10s %-30s%1\n").arg("").arg("").arg(transitions[i]);
            }
        }
    }
    
    output += QString("=").repeated(80) + "\n";
    output += QString("总状态数: %1\n").arg(dfa.states.size());
    
    return output;
}
