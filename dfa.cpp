/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：dfa.cpp
 * 标识符：SCNU_CS_QLW_DFA_CPP_ALIAS_001
 * 摘要/模块功能说明：DFA 构造与最小化实现（别名文件，内容同 module_auto.cpp）
 *
 * (3) 当前版本与作者信息
 * 当前版本号：V1.0.0
 * 作者/修改者：戚林伟 / 辅助修复者
 * 完成日期：2025-12-11
 *
 * (4) 版本历史信息
 * V1.0.0 【2025-12-11】 复制自 module_auto.cpp 以满足工程依赖
 **********************************************************************/

#include "dfa.h"
#include <algorithm>
#include <QQueue>
#include <QDebug>

/**
 * 函数功能: 构造 DFABuilder 对象
 * 输入参数: 无
 * 返 回 值: 无
 * 调用说明: 初始化内部状态计数器用于状态编号
 */
DFABuilder::DFABuilder() : stateCounter(0) {}

/**
 * 函数功能: 获取新的 DFA 状态编号
 * 输入参数: 无
 * 返 回 值: 新分配的状态 ID
 * 调用说明: 递增分配，保证唯一性
 */
int DFABuilder::getNewStateId() { return stateCounter++; }

/**
 * 函数功能: 计算给定 NFA 状态集合的 ε 闭包
 * 输入参数: states - 初始状态集合; nfa - 自动机
 * 返 回 值: 包含所有 ε 可达状态的集合
 * 调用说明: 使用 BFS 遍历 ε 边，集合并去重
 */
QSet<int> DFABuilder::epsilonClosure(const QSet<int>& states, const NFA& nfa) {
    QSet<int> closure = states;
    QQueue<int> queue;
    for (int state : states) queue.enqueue(state);
    while (!queue.isEmpty()) {
        int current = queue.dequeue();
        if (nfa.states.contains(current)) {
            const NFAState& nfaState = nfa.states[current];
            for (int epsTarget : nfaState.epsilonTransitions) {
                if (!closure.contains(epsTarget)) {
                    closure.insert(epsTarget);
                    queue.enqueue(epsTarget);
                }
            }
        }
    }
    return closure;
}

/**
 * 函数功能: 计算 move(states, symbol) 迁移结果
 * 输入参数: states - 当前状态集合; symbol - 输入符号; nfa - 自动机
 * 返 回 值: 经 symbol 转移可达的状态集合
 * 调用说明: 遍历集合并合并所有目标状态
 */
QSet<int> DFABuilder::move(const QSet<int>& states, QChar symbol, const NFA& nfa) {
    QSet<int> result;
    for (int state : states) {
        if (nfa.states.contains(state)) {
            const NFAState& nfaState = nfa.states[state];
            if (nfaState.transitions.contains(symbol)) {
                result.unite(nfaState.transitions[symbol]);
            }
        }
    }
    return result;
}

/**
 * 函数功能: 使用子集构造法将 NFA 转为 DFA
 * 输入参数: nfa - 非确定自动机
 * 返 回 值: 构造得到的 DFA
 * 调用说明: 收集字母表、计算初始闭包、BFS 遍历所有状态子集
 */
DFA DFABuilder::buildFromNFA(const NFA& nfa) {
    stateCounter = 0;
    DFA dfa;
    for (const NFAState& state : nfa.states) {
        for (auto it = state.transitions.begin(); it != state.transitions.end(); ++it) {
            dfa.alphabet.insert(it.key());
        }
    }
    QSet<int> startClosure = epsilonClosure(QSet<int>{nfa.startState}, nfa);
    DFAState startState;
    startState.id = getNewStateId();
    startState.nfaStates = startClosure;
    startState.isAccepting = startClosure.contains(nfa.acceptState);
    dfa.startState = startState.id;
    if (startState.isAccepting) dfa.acceptStates.insert(startState.id);
    dfa.states[startState.id] = startState;
    QQueue<int> workQueue;
    QMap<QString, int> stateSetToId;
    auto setToString = [](const QSet<int>& s) -> QString {
        QList<int> list = s.values();
        std::sort(list.begin(), list.end());
        QStringList strList;
        for (int i : list) strList << QString::number(i);
        return "{" + strList.join(",") + "}";
    };
    workQueue.enqueue(startState.id);
    stateSetToId[setToString(startClosure)] = startState.id;
    while (!workQueue.isEmpty()) {
        int currentId = workQueue.dequeue();
        DFAState& currentState = dfa.states[currentId];
        for (QChar symbol : dfa.alphabet) {
            QSet<int> moveResult = move(currentState.nfaStates, symbol, nfa);
            QSet<int> nextClosure = epsilonClosure(moveResult, nfa);
            if (nextClosure.isEmpty()) continue;
            QString nextKey = setToString(nextClosure);
            int nextId;
            if (stateSetToId.contains(nextKey)) {
                nextId = stateSetToId[nextKey];
            } else {
                DFAState newState;
                newState.id = getNewStateId();
                newState.nfaStates = nextClosure;
                newState.isAccepting = nextClosure.contains(nfa.acceptState);
                nextId = newState.id;
                if (newState.isAccepting) dfa.acceptStates.insert(nextId);
                dfa.states[nextId] = newState;
                stateSetToId[nextKey] = nextId;
                workQueue.enqueue(nextId);
            }
            currentState.transitions[symbol] = nextId;
            dfa.states[currentId] = currentState;
        }
    }
    return dfa;
}

/**
 * 函数功能: 在分割表中查找状态所属分组索引
 * 输入参数: state - 状态 ID; partition - 分割表
 * 返 回 值: 分组索引；未找到返回 -1
 * 调用说明: 最小化过程中用于等价性判断
 */
int DFABuilder::findPartition(int state, const QVector<QSet<int>>& partition) {
    for (int i = 0; i < partition.size(); i++) {
        if (partition[i].contains(state)) return i;
    }
    return -1;
}

/**
 * 函数功能: 判断两个状态在当前分割下是否等价
 * 输入参数: state1/state2 - 状态 ID; partition - 分割表; dfa - 自动机
 * 返 回 值: true 表示等价，false 表示不等价
 * 调用说明: 比较所有符号转换目标所在分组是否一致
 */
bool DFABuilder::areEquivalent(int state1, int state2, const QVector<QSet<int>>& partition, const DFA& dfa) {
    const DFAState& s1 = dfa.states[state1];
    const DFAState& s2 = dfa.states[state2];
    for (QChar symbol : dfa.alphabet) {
        int next1 = s1.transitions.value(symbol, -1);
        int next2 = s2.transitions.value(symbol, -1);
        if (next1 == -1 && next2 == -1) continue;
        if (next1 == -1 || next2 == -1) return false;
        int part1 = findPartition(next1, partition);
        int part2 = findPartition(next2, partition);
        if (part1 != part2) return false;
    }
    return true;
}

/**
 * 函数功能: 使用分割法最小化 DFA
 * 输入参数: dfa - 原始自动机
 * 返 回 值: 最小化后的自动机
 * 调用说明: 初始分组为接受/非接受，细化至稳定；起始分组优先编号 0
 */
DFA DFABuilder::minimizeDFA(const DFA& dfa) {
    if (dfa.states.isEmpty()) return dfa;
    QVector<QSet<int>> partition;
    QSet<int> accepting, nonAccepting;
    for (auto it = dfa.states.begin(); it != dfa.states.end(); ++it) {
        if (it.value().isAccepting) accepting.insert(it.key()); else nonAccepting.insert(it.key());
    }
    if (!nonAccepting.isEmpty()) partition.append(nonAccepting);
    if (!accepting.isEmpty()) partition.append(accepting);
    bool changed = true;
    while (changed) {
        changed = false;
        QVector<QSet<int>> newPartition;
        for (const QSet<int>& group : partition) {
            if (group.size() <= 1) { newPartition.append(group); continue; }
            QVector<QSet<int>> subgroups;
            QSet<int> remaining = group;
            while (!remaining.isEmpty()) {
                QList<int> remainingList = remaining.values();
                std::sort(remainingList.begin(), remainingList.end());
                int representative = remainingList.first();
                QSet<int> equivalentStates; equivalentStates.insert(representative);
                remaining.remove(representative);
                QSet<int> toRemove;
                for (int state : remaining) {
                    if (areEquivalent(representative, state, partition, dfa)) { equivalentStates.insert(state); toRemove.insert(state); }
                }
                remaining.subtract(toRemove);
                subgroups.append(equivalentStates);
            }
            if (subgroups.size() > 1) changed = true;
            newPartition.append(subgroups);
        }
        partition = newPartition;
    }
    DFA minDFA; minDFA.alphabet = dfa.alphabet; stateCounter = 0;
    QMap<int, int> oldToNew;
    int startGroupIndex = -1;
    for (int i = 0; i < partition.size(); i++) { if (partition[i].contains(dfa.startState)) { startGroupIndex = i; break; } }
    if (startGroupIndex == -1) { qDebug() << "错误：未找到起始状态所在的分组"; return dfa; }
    const QSet<int>& startGroup = partition[startGroupIndex];
    int startNewId = getNewStateId();
    QList<int> startGroupList = startGroup.values(); std::sort(startGroupList.begin(), startGroupList.end());
    int startRepresentative = startGroupList.first();
    for (int oldId : startGroup) oldToNew[oldId] = startNewId;
    DFAState startState2; startState2.id = startNewId;
    startState2.nfaStates = dfa.states[startRepresentative].nfaStates;
    startState2.isAccepting = dfa.states[startRepresentative].isAccepting;
    if (startState2.isAccepting) minDFA.acceptStates.insert(startNewId);
    minDFA.states[startNewId] = startState2; minDFA.startState = startNewId;
    QVector<QPair<int, int>> groupOrder;
    for (int i = 0; i < partition.size(); i++) {
        if (i == startGroupIndex) continue;
        QList<int> groupList = partition[i].values(); std::sort(groupList.begin(), groupList.end());
        int minStateId = groupList.first(); groupOrder.append(qMakePair(minStateId, i));
    }
    std::sort(groupOrder.begin(), groupOrder.end(), [](const QPair<int,int>& a, const QPair<int,int>& b){ return a.first < b.first; });
    for (const auto& pair : groupOrder) {
        int groupIndex = pair.second; const QSet<int>& group = partition[groupIndex];
        int newId = getNewStateId(); QList<int> groupList = group.values(); std::sort(groupList.begin(), groupList.end());
        int representative = groupList.first(); for (int oldId : group) oldToNew[oldId] = newId;
        DFAState newState; newState.id = newId; newState.nfaStates = dfa.states[representative].nfaStates; newState.isAccepting = dfa.states[representative].isAccepting;
        if (newState.isAccepting) minDFA.acceptStates.insert(newId);
        minDFA.states[newId] = newState;
    }
    QList<int> newStateIds = minDFA.states.keys(); std::sort(newStateIds.begin(), newStateIds.end());
    for (int newId : newStateIds) {
        int oldRepresentative = -1;
        for (auto it = oldToNew.begin(); it != oldToNew.end(); ++it) { if (it.value() == newId) { oldRepresentative = it.key(); break; } }
        if (oldRepresentative == -1) continue;
        const DFAState& oldState = dfa.states[oldRepresentative];
        QList<QChar> symbols = oldState.transitions.keys(); std::sort(symbols.begin(), symbols.end());
        for (QChar symbol : symbols) { int oldTarget = oldState.transitions[symbol]; int newTarget = oldToNew[oldTarget]; minDFA.states[newId].transitions[symbol] = newTarget; }
    }
    qDebug() << "最小化DFA完成: 原" << dfa.states.size() << "个状态 -> " << minDFA.states.size() << "个状态";
    qDebug() << "起始状态: " << minDFA.startState;
    return minDFA;
}

/**
 * 函数功能: 生成 DFA 状态转换表的文本表示
 * 输入参数: dfa - 自动机
 * 返 回 值: 可读的表格字符串
 * 调用说明: 用于调试与展示，按状态/符号输出目标状态
 */
QString DFABuilder::getDFATableString(const DFA& dfa) {
    QString output; output += "DFA状态转换表\n"; output += QString("=").repeated(80) + "\n"; output += QString("起始状态: %1\n").arg(dfa.startState);
    QStringList acceptList; for (int state : dfa.acceptStates) { acceptList << QString::number(state); }
    output += QString("接受状态: {%1}\n\n").arg(acceptList.join(", "));
    QList<int> stateIds = dfa.states.keys(); std::sort(stateIds.begin(), stateIds.end()); QList<QChar> symbols = dfa.alphabet.values(); std::sort(symbols.begin(), symbols.end());
    output += "状态\t| 接受\t| "; for (QChar c : symbols) output += QString("%1\t").arg(c); output += "\n";
    output += QString("-").repeated(80) + "\n";
    for (int id : stateIds) {
        const DFAState& s = dfa.states[id]; output += QString("%1\t| %2\t| ").arg(id).arg(s.isAccepting ? "Y" : "N");
        for (QChar c : symbols) { int target = s.transitions.value(c, -1); output += (target == -1 ? "-\t" : QString::number(target) + "\t"); }
        output += "\n";
    }
    return output;
}
