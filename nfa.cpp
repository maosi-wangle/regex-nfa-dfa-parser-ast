/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：nfa.cpp
 * 标识符：SCNU_CS_QLW_NFA_CPP_001
 * 摘要/模块功能说明：实现NFA构造与展示，支持正则到自动机转换
 *
 * (3) 当前版本与作者信息
 * 当前版本号：V1.0.0
 * 作者/修改者：戚林伟
 * 完成日期：2025-12-10
 *
 * (4) 版本历史信息
 * V1.0.0 【2025-12-10】 戚林伟 - 初始版本，完成模块核心功能开发
 **********************************************************************/

#include "nfa.h"
#include <QStack>
#include <QDebug>

/*******************************************************************************
 * 函数名称: NFABuilder::NFABuilder
 * 函数功能: NFABuilder类的构造函数,初始化状态计数器
 * 输入参数: 无
 * 输出参数: 无
 * 返 回 值: 无
 * 调用说明: 创建NFABuilder对象时自动调用,状态计数器初始化为0
 ******************************************************************************/
NFABuilder::NFABuilder() : stateCounter(0) {}

/*******************************************************************************
 * 函数名称: NFABuilder::getNewStateId
 * 函数功能: 获取一个新的状态ID,用于NFA状态编号
 * 输入参数: 无
 * 输出参数: 无
 * 返 回 值: int - 新分配的状态ID
 * 调用说明: 每次调用返回递增的状态编号,确保状态ID的唯一性
 ******************************************************************************/
int NFABuilder::getNewStateId() {
    return stateCounter++;
}

/*******************************************************************************
 * 函数名称: NFABuilder::createBasicNFA
 * 函数功能: 创建识别单个字符的基本NFA
 * 输入参数: c - 要识别的字符
 * 输出参数: 无
 * 返 回 值: NFA - 包含起始状态和接受状态的基本NFA
 * 调用说明: Thompson构造法的基本操作,用于构造最简单的NFA单元
 *          生成的NFA有2个状态:起始状态通过字符c转换到接受状态
 ******************************************************************************/
NFA NFABuilder::createBasicNFA(QChar c) {
    NFA nfa;
    nfa.startState = getNewStateId();
    nfa.acceptState = getNewStateId();
    
    // 创建起始状态
    NFAState start, accept;
    start.id = nfa.startState;
    start.isAccepting = false;
    start.transitions[c].insert(nfa.acceptState);  // 通过字符c转换到接受状态
    
    // 创建接受状态
    accept.id = nfa.acceptState;
    accept.isAccepting = true;
    
    nfa.states[nfa.startState] = start;
    nfa.states[nfa.acceptState] = accept;
    
    return nfa;
}

/*******************************************************************************
 * 函数名称: NFABuilder::createEpsilonNFA
 * 函数功能: 创建只包含ε转换的基本NFA
 * 输入参数: 无
 * 输出参数: 无
 * 返 回 值: NFA - 起始状态通过ε直接转换到接受状态的NFA
 * 调用说明: 用于处理空串或作为复合NFA构造的辅助单元
 ******************************************************************************/
NFA NFABuilder::createEpsilonNFA() {
    NFA nfa;
    nfa.startState = getNewStateId();
    nfa.acceptState = getNewStateId();
    
    NFAState start, accept;
    start.id = nfa.startState;
    start.isAccepting = false;
    start.epsilonTransitions.insert(nfa.acceptState);  // ε转换到接受状态
    
    accept.id = nfa.acceptState;
    accept.isAccepting = true;
    
    nfa.states[nfa.startState] = start;
    nfa.states[nfa.acceptState] = accept;
    
    return nfa;
}

/*******************************************************************************
 * 函数名称: NFABuilder::concatenate
 * 函数功能: 连接两个NFA,实现正则表达式的连接运算(AB)
 * 输入参数: nfa1 - 第一个NFA(对应A)
 *          nfa2 - 第二个NFA(对应B)
 * 输出参数: 无
 * 返 回 值: NFA - 连接后的新NFA,识别AB
 * 调用说明: Thompson构造法的连接操作,nfa1的接受状态通过ε转换连接到nfa2的起始状态
 *          结果NFA的起始状态为nfa1的起始状态,接受状态为nfa2的接受状态
 ******************************************************************************/
NFA NFABuilder::concatenate(NFA nfa1, NFA nfa2) {
    NFA result;
    result.startState = nfa1.startState;
    result.acceptState = nfa2.acceptState;
    
    // 合并两个NFA的所有状态
    mergeNFA(result, nfa1);
    mergeNFA(result, nfa2);
    
    // 将nfa1的接受状态改为非接受状态,并添加ε转换到nfa2的起始状态
    result.states[nfa1.acceptState].isAccepting = false;
    result.states[nfa1.acceptState].epsilonTransitions.insert(nfa2.startState);
    
    return result;
}

/*******************************************************************************
 * 函数名称: NFABuilder::alternate
 * 函数功能: 实现两个NFA的选择运算,对应正则表达式的或运算(A|B)
 * 输入参数: nfa1 - 第一个NFA(对应A)
 *          nfa2 - 第二个NFA(对应B)
 * 输出参数: 无
 * 返 回 值: NFA - 选择运算后的新NFA,识别A或B
 * 调用说明: Thompson构造法的选择操作,创建新的起始状态和接受状态
 *          新起始状态通过ε分别转换到nfa1和nfa2的起始状态
 *          nfa1和nfa2的接受状态都通过ε转换到新的接受状态
 ******************************************************************************/
NFA NFABuilder::alternate(NFA nfa1, NFA nfa2) {
    NFA result;
    result.startState = getNewStateId();
    result.acceptState = getNewStateId();
    
    // 创建新的起始状态,ε转换到两个子NFA的起始状态
    NFAState newStart, newAccept;
    newStart.id = result.startState;
    newStart.isAccepting = false;
    newStart.epsilonTransitions.insert(nfa1.startState);
    newStart.epsilonTransitions.insert(nfa2.startState);
    
    // 创建新的接受状态
    newAccept.id = result.acceptState;
    newAccept.isAccepting = true;
    
    result.states[result.startState] = newStart;
    result.states[result.acceptState] = newAccept;
    
    // 合并两个NFA的所有状态
    mergeNFA(result, nfa1);
    mergeNFA(result, nfa2);
    
    // 两个子NFA的接受状态改为非接受,并添加ε转换到新的接受状态
    result.states[nfa1.acceptState].isAccepting = false;
    result.states[nfa1.acceptState].epsilonTransitions.insert(result.acceptState);
    result.states[nfa2.acceptState].isAccepting = false;
    result.states[nfa2.acceptState].epsilonTransitions.insert(result.acceptState);
    
    return result;
}

/*******************************************************************************
 * 函数名称: NFABuilder::kleeneStar
 * 函数功能: 实现NFA的Kleene闭包运算,对应正则表达式的*运算(A*)
 * 输入参数: nfa - 输入NFA(对应A)
 * 输出参数: 无
 * 返 回 值: NFA - Kleene闭包后的新NFA,识别A的0次或多次重复
 * 调用说明: Thompson构造法的闭包操作
 *          新起始状态可以ε转换到原NFA起始状态或直接到新接受状态(匹配空串)
 *          原NFA接受状态可以ε转换回原起始状态(循环)或到新接受状态(结束)
 ******************************************************************************/
NFA NFABuilder::kleeneStar(NFA nfa) {
    NFA result;
    result.startState = getNewStateId();
    result.acceptState = getNewStateId();
    
    // 创建新起始状态:可以进入原NFA或直接接受空串
    NFAState newStart, newAccept;
    newStart.id = result.startState;
    newStart.isAccepting = false;
    newStart.epsilonTransitions.insert(nfa.startState);      // 进入原NFA
    newStart.epsilonTransitions.insert(result.acceptState);  // 接受空串
    
    newAccept.id = result.acceptState;
    newAccept.isAccepting = true;
    
    result.states[result.startState] = newStart;
    result.states[result.acceptState] = newAccept;
    
    mergeNFA(result, nfa);
    
    // 原NFA接受状态:可以循环回起始状态或结束到新接受状态
    result.states[nfa.acceptState].isAccepting = false;
    result.states[nfa.acceptState].epsilonTransitions.insert(nfa.startState);      // 循环
    result.states[nfa.acceptState].epsilonTransitions.insert(result.acceptState);  // 结束
    
    return result;
}

/*******************************************************************************
 * 函数名称: NFABuilder::oneOrMore
 * 函数功能: 实现NFA的正闭包运算,对应正则表达式的+运算(A+)
 * 输入参数: nfa - 输入NFA(对应A)
 * 输出参数: 无
 * 返 回 值: NFA - 正闭包后的新NFA,识别A的1次或多次重复
 * 调用说明: 与Kleene闭包类似,但不接受空串,至少匹配一次
 *          原NFA接受状态可以循环回起始状态或结束到新接受状态
 ******************************************************************************/
NFA NFABuilder::oneOrMore(NFA nfa) {
    NFA result;
    result.startState = nfa.startState;  // 直接使用原起始状态,不接受空串
    result.acceptState = getNewStateId();
    
    mergeNFA(result, nfa);
    
    // 创建新接受状态
    NFAState newAccept;
    newAccept.id = result.acceptState;
    newAccept.isAccepting = true;
    result.states[result.acceptState] = newAccept;
    
    // 原接受状态:可以循环或结束
    result.states[nfa.acceptState].isAccepting = false;
    result.states[nfa.acceptState].epsilonTransitions.insert(nfa.startState);      // 循环
    result.states[nfa.acceptState].epsilonTransitions.insert(result.acceptState);  // 结束
    
    return result;
}

/*******************************************************************************
 * 函数名称: NFABuilder::optional
 * 函数功能: 实现NFA的可选运算,对应正则表达式的?运算(A?)
 * 输入参数: nfa - 输入NFA(对应A)
 * 输出参数: 无
 * 返 回 值: NFA - 可选运算后的新NFA,识别A的0次或1次出现
 * 调用说明: 新起始状态可以ε转换到原NFA起始状态或直接到新接受状态
 *          原NFA接受状态ε转换到新接受状态
 ******************************************************************************/
NFA NFABuilder::optional(NFA nfa) {
    NFA result;
    result.startState = getNewStateId();
    result.acceptState = getNewStateId();
    
    // 新起始状态:可以进入原NFA或直接接受空串
    NFAState newStart, newAccept;
    newStart.id = result.startState;
    newStart.isAccepting = false;
    newStart.epsilonTransitions.insert(nfa.startState);      // 进入原NFA
    newStart.epsilonTransitions.insert(result.acceptState);  // 跳过原NFA,接受空串
    
    newAccept.id = result.acceptState;
    newAccept.isAccepting = true;
    
    result.states[result.startState] = newStart;
    result.states[result.acceptState] = newAccept;
    
    mergeNFA(result, nfa);
    
    // 原接受状态转换到新接受状态
    result.states[nfa.acceptState].isAccepting = false;
    result.states[nfa.acceptState].epsilonTransitions.insert(result.acceptState);
    
    return result;
}

/*******************************************************************************
 * 函数名称: NFABuilder::charClass
 * 函数功能: 创建识别字符类的NFA,对应正则表达式的字符集合
 * 输入参数: chars - 字符串,包含字符类中的所有字符
 * 输出参数: 无
 * 返 回 值: NFA - 识别chars中任意一个字符的NFA
 * 调用说明: 通过对每个字符创建基本NFA并用alternate运算连接实现
 *          例如[abc]会被转换为(a|b|c)
 ******************************************************************************/
NFA NFABuilder::charClass(const QString& chars) {
    if (chars.isEmpty()) return createEpsilonNFA();
    
    // 为第一个字符创建基本NFA
    NFA result = createBasicNFA(chars[0]);
    
    // 对剩余字符依次进行或运算
    for (int i = 1; i < chars.length(); i++) {
        NFA charNFA = createBasicNFA(chars[i]);
        result = alternate(result, charNFA);
    }
    
    return result;
}

/*******************************************************************************
 * 函数名称: NFABuilder::mergeNFA
 * 函数功能: 将源NFA的所有状态合并到目标NFA中
 * 输入参数: target - 目标NFA(引用,会被修改)
 *          source - 源NFA(不会被修改)
 * 输出参数: target - 合并后包含source所有状态的NFA
 * 返 回 值: 无
 * 调用说明: 用于NFA构造过程中的状态集合合并,直接复制所有状态映射
 ******************************************************************************/
void NFABuilder::mergeNFA(NFA& target, const NFA& source) {
    // 将source的所有状态复制到target
    for (auto it = source.states.begin(); it != source.states.end(); ++it) {
        target.states[it.key()] = it.value();
    }
}

/*******************************************************************************
 * 函数名称: NFABuilder::mergeMultipleNFAs
 * 函数功能: 合并多个NFA为一个统一的NFA,用于多Token识别
 * 输入参数: nfas - NFA向量,包含多个待合并的NFA
 * 输出参数: 无
 * 返 回 值: NFA - 合并后的统一NFA,可识别任意一个输入NFA的模式
 * 调用说明: 创建超级起始状态和超级接受状态
 *          超级起始状态ε转换到所有子NFA的起始状态
 *          所有子NFA的接受状态ε转换到超级接受状态
 *          合并前对所有NFA重新编号以避免状态ID冲突
 ******************************************************************************/
NFA NFABuilder::mergeMultipleNFAs(const QVector<NFA>& nfas) {
    if (nfas.isEmpty()) {
        return createEpsilonNFA();
    }
    
    if (nfas.size() == 1) {
        return nfas[0];
    }
    
    qDebug() << "=== 开始合并" << nfas.size() << "个NFA ===";
    
    // 第一步:重新编号所有状态，避免冲突
    stateCounter = 0;
    QVector<NFA> renumberedNFAs;
    
    for (const NFA& nfa : nfas) {
        NFA newNFA;
        QMap<int, int> currentMap;  // 旧ID到新ID的映射表
        
        // 为当前NFA的所有状态分配新ID
        for (auto it = nfa.states.begin(); it != nfa.states.end(); ++it) {
            int oldId = it.key();
            int newId = getNewStateId();
            currentMap[oldId] = newId;
        }
        
        // 复制状态并更新ID和转换关系
        for (auto it = nfa.states.begin(); it != nfa.states.end(); ++it) {
            int oldId = it.key();
            int newId = currentMap[oldId];
            
            NFAState newState;
            newState.id = newId;
            newState.isAccepting = it.value().isAccepting;
            
            // 更新字符转换的目标状态ID
            for (auto trans = it.value().transitions.begin(); trans != it.value().transitions.end(); ++trans) {
                QChar c = trans.key();
                QSet<int> newTargets;
                for (int oldTarget : trans.value()) {
                    newTargets.insert(currentMap[oldTarget]);
                }
                newState.transitions[c] = newTargets;
            }
            
            // 更新ε转换的目标状态ID
            for (int oldTarget : it.value().epsilonTransitions) {
                newState.epsilonTransitions.insert(currentMap[oldTarget]);
            }
            
            newNFA.states[newId] = newState;
        }
        
        // 更新起始和接受状态ID
        newNFA.startState = currentMap[nfa.startState];
        newNFA.acceptState = currentMap[nfa.acceptState];
        
        renumberedNFAs.append(newNFA);
        
        qDebug() << "重新编号NFA: 起始状态" << newNFA.startState << "接受状态" << newNFA.acceptState;
    }
    
    // 第二步:创建超级起始状态和超级接受状态
    NFA result;
    result.startState = getNewStateId();
    result.acceptState = getNewStateId();
    
    NFAState superStart, superAccept;
    superStart.id = result.startState;
    superStart.isAccepting = false;
    
    superAccept.id = result.acceptState;
    superAccept.isAccepting = true;
    
    qDebug() << "创建超级起始状态:" << result.startState << "超级接受状态:" << result.acceptState;
    
    // 第三步:从超级起始状态连接到所有子NFA的起始状态
    for (const NFA& nfa : renumberedNFAs) {
        superStart.epsilonTransitions.insert(nfa.startState);
        qDebug() << "超级起始状态 ε→" << nfa.startState;
    }
    
    result.states[result.startState] = superStart;
    result.states[result.acceptState] = superAccept;
    
    // 第四步:合并所有子NFA的状态
    for (const NFA& nfa : renumberedNFAs) {
        for (auto it = nfa.states.begin(); it != nfa.states.end(); ++it) {
            // 复制状态,确保不直接修改原状态
            NFAState state = it.value();
            
            // 将子NFA的接受状态改为非接受状态,并添加ε转换到超级接受状态
            if (it.key() == nfa.acceptState) {
                state.isAccepting = false;
                state.epsilonTransitions.insert(result.acceptState);
                qDebug() << "子NFA接受状态" << it.key() << "ε→ 超级接受状态" << result.acceptState << "(已设为非接受)";
            }
            
            result.states[it.key()] = state;
        }
    }
    
    qDebug() << "=== 合并完成，总状态数:" << result.states.size() << "===";
    
    return result;
}

/*******************************************************************************
 * 函数名称: NFABuilder::parseCharClass
 * 函数功能: 解析字符类表达式,如[a-z]、[0-9]、[^abc]等
 * 输入参数: regex - 正则表达式字符串
 *          pos - 当前解析位置(引用,会被更新)
 * 输出参数: pos - 更新为字符类结束后的位置
 * 返 回 值: NFA - 识别该字符类的NFA
 * 调用说明: 支持字符范围(a-z)和字符列表([abc])
 *          支持取反操作(^),如[^0-9]表示非数字
 *          pos指向'['时调用,返回时pos指向']'之后
 ******************************************************************************/
NFA NFABuilder::parseCharClass(const QString& regex, int& pos) {
    pos++; // 跳过 '['
    QString chars;
    bool negate = false;
    
    // 检查是否是取反字符类 [^...]
    if (pos < regex.length() && regex[pos] == '^') {
        negate = true;
        pos++;
    }
    
    // 解析字符类内容
    while (pos < regex.length() && regex[pos] != ']') {
        if (pos + 2 < regex.length() && regex[pos + 1] == '-') {
            // 字符范围 a-z
            QChar start = regex[pos];
            QChar end = regex[pos + 2];
            for (int c = start.unicode(); c <= end.unicode(); c++) {
                chars += QChar(c);
            }
            pos += 3;
        } else {
            // 单个字符
            chars += regex[pos];
            pos++;
        }
    }
    
    if (pos < regex.length()) pos++; // 跳过 ']'
    
    // TODO: 支持取反操作(需要知道完整字符集)
    return charClass(chars);
}

/*******************************************************************************
 * 函数名称: NFABuilder::parseAtom
 * 函数功能: 解析正则表达式的原子单元(最小单位)
 * 输入参数: regex - 正则表达式字符串
 *          pos - 当前解析位置(引用,会被更新)
 * 输出参数: pos - 更新为原子解析结束后的位置
 * 返 回 值: NFA - 识别该原子的NFA
 * 调用说明: 原子包括:
 *          1. 单个字符
 *          2. 转义字符(\t, \n等)
 *          3. 字符类[...]
 *          4. 括号分组(...)
 *          遇到运算符或结束符返回epsilon NFA
 ******************************************************************************/
NFA NFABuilder::parseAtom(const QString& regex, int& pos) {
    // 跳过前导空格
    while (pos < regex.length() && regex[pos].isSpace()) {
        pos++;
    }
    
    if (pos >= regex.length()) {
        qDebug() << "parseAtom: 到达末尾，返回epsilon NFA";
        return createEpsilonNFA();
    }
    
    QChar c = regex[pos];
    qDebug() << "parseAtom: 处理字符" << c << "位置" << pos;
    
    if (c == '(') {
        // 括号分组
        pos++; // 跳过 '('
        qDebug() << "parseAtom: 进入分组";
        NFA nfa = parseExpression(regex, pos);
        
        // 跳过空格
        while (pos < regex.length() && regex[pos].isSpace()) {
            pos++;
        }
        if (pos < regex.length() && regex[pos] == ')') {
            pos++; // 跳过 ')'
            qDebug() << "parseAtom: 分组结束";
        }
        return nfa;
    } else if (c == '[') {
        // 字符类
        qDebug() << "parseAtom: 处理字符类";
        return parseCharClass(regex, pos);
    } else if (c == '\\' && pos + 1 < regex.length()) {
        // 转义字符
        pos++; // 跳过 '\'
        QChar escapedChar = regex[pos];
        qDebug() << "parseAtom: 转义字符" << escapedChar;
        NFA nfa = createBasicNFA(escapedChar);
        pos++;
        return nfa;
    } else if (c == '|') {
        // 或运算符,返回空NFA
        qDebug() << "parseAtom: 遇到|，返回epsilon NFA";
        return createEpsilonNFA();
    } else if (c == '*' || c == '+' || c == '?') {
        // 运算符,返回空NFA
        qDebug() << "parseAtom: 遇到运算符" << c << "，返回epsilon NFA";
        return createEpsilonNFA();
    } else if (c == ')') {
        // 右括号,返回空NFA
        qDebug() << "parseAtom: 遇到)，返回epsilon NFA";
        return createEpsilonNFA();
    } else {
        // 普通字符
        qDebug() << "parseAtom: 创建字符" << c << "的NFA";
        NFA nfa = createBasicNFA(c);
        pos++;
        return nfa;
    }
}

/*******************************************************************************
 * 函数名称: NFABuilder::parseFactor
 * 函数功能: 解析正则表达式的因子(原子+运算符),处理*、+、?运算
 * 输入参数: regex - 正则表达式字符串
 *          pos - 当前解析位置(引用,会被更新)
 * 输出参数: pos - 更新为因子解析结束后的位置
 * 返 回 值: NFA - 识别该因子的NFA
 * 调用说明: 先调用parseAtom解析原子,然后处理其后的*、+、?运算符
 *          可能有多个运算符连续出现,如a*+表示(a*)+
 ******************************************************************************/
NFA NFABuilder::parseFactor(const QString& regex, int& pos) {
    qDebug() << "parseFactor: 位置" << pos << "字符:" << (pos < regex.length() ? QString(regex[pos]) : "EOF");
    
    // 跳过前导空格
    while (pos < regex.length() && regex[pos].isSpace()) {
        pos++;
    }
    
    // 解析原子
    NFA nfa = parseAtom(regex, pos);
    qDebug() << "parseFactor: atom解析完，位置" << pos;
    
    // 处理后缀运算符 *, +, ?
    while (pos < regex.length()) {
        // 跳过空格
        while (pos < regex.length() && regex[pos].isSpace()) {
            pos++;
        }
        
        if (pos >= regex.length()) break;
        
        QChar c = regex[pos];
        if (c == '*') {
            // Kleene闭包
            nfa = kleeneStar(nfa);
            pos++;
            qDebug() << "parseFactor: 应用*运算符";
        } else if (c == '+') {
            // 正闭包
            nfa = oneOrMore(nfa);
            pos++;
            qDebug() << "parseFactor: 应用+运算符";
        } else if (c == '?') {
            // 可选
            nfa = optional(nfa);
            pos++;
            qDebug() << "parseFactor: 应用?运算符";
        } else {
            break;
        }
    }
    
    return nfa;
}

/*******************************************************************************
 * 函数名称: NFABuilder::parseTerm
 * 函数功能: 解析正则表达式的项(多个因子的连接),处理连接运算
 * 输入参数: regex - 正则表达式字符串
 *          pos - 当前解析位置(引用,会被更新)
 * 输出参数: pos - 更新为项解析结束后的位置
 * 返 回 值: NFA - 识别该项的NFA
 * 调用说明: 连续调用parseFactor解析多个因子,并用concatenate连接
 *          遇到|或)或字符串结束时停止
 ******************************************************************************/
NFA NFABuilder::parseTerm(const QString& regex, int& pos) {
    qDebug() << "parseTerm: 位置" << pos << "字符:" << (pos < regex.length() ? QString(regex[pos]) : "EOF");
    
    // 跳过前导空格
    while (pos < regex.length() && regex[pos].isSpace()) {
        pos++;
    }
    
    // 如果遇到 | 或 ) 或结束，返回空NFA
    if (pos >= regex.length() || regex[pos] == '|' || regex[pos] == ')') {
        qDebug() << "parseTerm: 遇到终止符，返回epsilon NFA";
        return createEpsilonNFA();
    }
    
    // 解析第一个因子
    NFA nfa = parseFactor(regex, pos);
    qDebug() << "parseTerm: 第一个factor解析完，位置" << pos;
    
    int concatCount = 0;
    // 连接后续的因子
    while (pos < regex.length()) {
        // 跳过空格
        while (pos < regex.length() && regex[pos].isSpace()) {
            pos++;
        }
        
        // 遇到终止符停止
        if (pos >= regex.length() || regex[pos] == '|' || regex[pos] == ')') {
            break;
        }
        
        concatCount++;
        qDebug() << "parseTerm: 准备连接第" << (concatCount + 1) << "个factor，位置" << pos;
        
        // 解析下一个因子并连接
        NFA next = parseFactor(regex, pos);
        nfa = concatenate(nfa, next);
        
        qDebug() << "parseTerm: 第" << (concatCount + 1) << "个factor连接完成，位置" << pos;
    }
    
    qDebug() << "parseTerm: 完成，共连接" << concatCount << "个字符";
    return nfa;
}

/*******************************************************************************
 * 函数名称: NFABuilder::parseExpression
 * 函数功能: 解析完整的正则表达式,处理|运算(选择)
 * 输入参数: regex - 正则表达式字符串
 *          pos - 当前解析位置(引用,会被更新)
 * 输出参数: pos - 更新为表达式解析结束后的位置
 * 返 回 值: NFA - 识别该表达式的NFA
 * 调用说明: 这是递归下降解析的顶层函数
 *          连续调用parseTerm解析多个项,并用alternate连接
 *          遇到)或字符串结束时停止
 ******************************************************************************/
NFA NFABuilder::parseExpression(const QString& regex, int& pos) {
    qDebug() << "parseExpression: 位置" << pos << "字符:" << (pos < regex.length() ? QString(regex[pos]) : "EOF");
    
    // 跳过前导空格
    while (pos < regex.length() && regex[pos].isSpace()) {
        pos++;
    }
    
    // 解析第一个项
    NFA nfa = parseTerm(regex, pos);
    qDebug() << "parseExpression: 第一个term解析完，位置" << pos;
    
    int orCount = 0;
    // 处理|运算符,连接多个项
    while (pos < regex.length()) {
        // 跳过空格
        while (pos < regex.length() && regex[pos].isSpace()) {
            pos++;
        }
        
        // 不是|运算符,停止
        if (pos >= regex.length() || regex[pos] != '|') {
            break;
        }
        
        orCount++;
        qDebug() << "parseExpression: 遇到第" << orCount << "个|，位置" << pos;
        
        pos++; // 跳过 '|'
        
        // 跳过 '|' 后的空格
        while (pos < regex.length() && regex[pos].isSpace()) {
            pos++;
        }
        
        qDebug() << "parseExpression: 准备解析下一个term，位置" << pos << "字符:" << (pos < regex.length() ? QString(regex[pos]) : "EOF");
        
        // 解析下一个项并用或运算连接
        NFA next = parseTerm(regex, pos);
        nfa = alternate(nfa, next);
        
        qDebug() << "parseExpression: 第" << (orCount + 1) << "个term解析完，位置" << pos;
    }
    
    qDebug() << "parseExpression: 完成，共处理" << orCount << "个|运算";
    return nfa;
}

/*******************************************************************************
 * 函数名称: NFABuilder::buildFromRegex
 * 函数功能: 从正则表达式字符串构造NFA的主入口函数
 * 输入参数: regex - 正则表达式字符串
 * 输出参数: 无
 * 返 回 值: NFA - 识别该正则表达式的NFA
 * 调用说明: 这是对外的主要接口,内部调用递归下降解析器
 *          支持的正则表达式特性:
 *          - 基本字符
 *          - 字符类[...]
 *          - 连接(隐式)
 *          - 选择|
 *          - 闭包*
 *          - 正闭包+
 *          - 可选?
 *          - 分组()
 *          - 转义\
 ******************************************************************************/
NFA NFABuilder::buildFromRegex(const QString& regex) {
    stateCounter = 0;  // 重置状态计数器
    int pos = 0;
    
    qDebug() << "=== 开始解析正则表达式 ===" << regex;
    NFA result = parseExpression(regex, pos);
    qDebug() << "=== 解析完成，最终位置:" << pos << "总长度:" << regex.length() << "===";
    
    return result;
}

/*******************************************************************************
 * 函数名称: NFABuilder::getNFATableString
 * 函数功能: 生成NFA状态转换表的文本表示
 * 输入参数: nfa - NFA自动机
 * 输出参数: 无
 * 返 回 值: QString - 格式化的表格字符串
 * 调用说明: 用于调试和显示NFA结构
 *          输出包括:起始状态、接受状态、所有状态的转换关系(包括ε转换)
 ******************************************************************************/
QString NFABuilder::getNFATableString(const NFA& nfa) {
    QString output;
    output += "NFA状态转换表\n";
    output += QString("=").repeated(80) + "\n";
    output += QString("起始状态: %1\n").arg(nfa.startState);
    output += QString("接受状态: %1\n\n").arg(nfa.acceptState);
    
    output += QString("%-10s %-15s %-30s\n").arg("状态").arg("类型").arg("转换");
    output += QString("-").repeated(80) + "\n";
    
    // 按状态ID排序输出
    QList<int> stateIds = nfa.states.keys();
    std::sort(stateIds.begin(), stateIds.end());
    
    for (int stateId : stateIds) {
        const NFAState& state = nfa.states[stateId];
        
        // 标识状态类型
        QString stateType = state.isAccepting ? "[接受]" : "";
        if (stateId == nfa.startState) stateType = "[起始]";
        
        output += QString("%-10d %-15s").arg(stateId).arg(stateType);
        
        QStringList transitions;
        
        // 列出所有字符转换
        for (auto it = state.transitions.begin(); it != state.transitions.end(); ++it) {
            QChar c = it.key();
            // 处理不可打印字符
            QString charStr = (c.isPrint() && c != ' ') ? QString(c) : QString("\\x%1").arg((int)c.unicode(), 2, 16, QChar('0'));
            
            QList<int> targets = it.value().values();
            std::sort(targets.begin(), targets.end());
            for (int target : targets) {
                transitions.append(QString("%1 → %2").arg(charStr).arg(target));
            }
        }
        
        // 列出所有ε转换
        if (!state.epsilonTransitions.isEmpty()) {
            QList<int> epsilonTargets = state.epsilonTransitions.values();
            std::sort(epsilonTargets.begin(), epsilonTargets.end());
            for (int target : epsilonTargets) {
                transitions.append(QString("ε → %1").arg(target));
            }
        }
        
        // 输出转换关系
        if (transitions.isEmpty()) {
            output += "无转换\n";
        } else {
            output += transitions[0] + "\n";
            // 多行转换对齐输出
            for (int i = 1; i < transitions.size(); i++) {
                output += QString("%-10s %-15s%1\n").arg("").arg("").arg(transitions[i]);
            }
        }
    }
    
    output += QString("=").repeated(80) + "\n";
    output += QString("总状态数: %1\n").arg(nfa.states.size());
    
    return output;
}
