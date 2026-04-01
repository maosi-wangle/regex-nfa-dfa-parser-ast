/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：parser.cpp
 * 标识符：SCNU_CS_QLW_PARSER_CPP_001
 * 摘要/模块功能说明：实现 LR(1) 语法分析器，支持移进规约与错误处理
 *
 * (3) 当前版本与作者信息
 * 当前版本号：V1.0.0
 * 作者/修改者：戚林伟
 * 完成日期：2025-12-10
 *
 * (4) 版本历史信息
 * V1.0.0 【2025-12-10】 戚林伟 - 初始版本，完成模块核心功能开发
 **********************************************************************/

#include "parser.h"
#include <QStringList>
#include <QStack>
#include <QDebug>

LR1Parser::LR1Parser(const LR1ParseTable& table, const Grammar& g)
    : parseTable(table), grammar(g) {
    // 输出文法信息用于调试
    qDebug() << "=== LR1Parser初始化 ===";
    qDebug() << "文法产生式数量:" << g.getProductions().size();
    QVector<Production> prods = g.getProductions();
    for (int i = 0; i < prods.size(); i++) {
        qDebug() << "  产生式" << i << ":" << prods[i].toString();
    }
}

void LR1Parser::setTokenMapping(const QMap<int, QString>& mapping) {
    tokenMapping = mapping;
    qDebug() << "Token映射已设置，共" << mapping.size() << "个映射";
    for (auto it = mapping.begin(); it != mapping.end(); ++it) {
        qDebug() << "  " << it.key() << "->" << it.value();
    }
}

QVector<LexToken> LR1Parser::parseLexFile(const QString& lexContent) {
    QVector<LexToken> tokens;
    QStringList lines = lexContent.split('\n', Qt::SkipEmptyParts);
    
    for (const QString& line : lines) {
        QString trimmed = line.trimmed();
        if (trimmed.isEmpty()) continue;
        
        // 格式: lexeme tokenCode
        QStringList parts = trimmed.split(QRegularExpression("\\s+"));
        if (parts.size() >= 2) {
            LexToken token;
            token.lexeme = parts[0];
            token.tokenCode = parts[1].toInt();
            
            // 查找对应的文法符号
            if (tokenMapping.contains(token.tokenCode)) {
                token.tokenName = tokenMapping[token.tokenCode];
            }
            
            tokens.append(token);
            qDebug() << "Token:" << token.lexeme << "Code:" << token.tokenCode << "Symbol:" << token.tokenName;
        }
    }
    
    qDebug() << "解析lex文件完成，共" << tokens.size() << "个token";
    return tokens;
}

QString LR1Parser::tokenToSymbol(const LexToken& token) {
    // 首先检查tokenName（从映射表获取的）
    if (!token.tokenName.isEmpty()) {
        return token.tokenName;
    }
    
    // 如果映射表中有这个编码，使用映射
    if (tokenMapping.contains(token.tokenCode)) {
        return tokenMapping[token.tokenCode];
    }
    
    // 否则尝试直接使用词素
    return token.lexeme;
}

QString LR1Parser::getProductionString(int prodIndex) {
    QVector<Production> prods = grammar.getProductions();
    if (prodIndex < 0 || prodIndex >= prods.size()) {
        return QString("无效的产生式索引: %1").arg(prodIndex);
    }
    
    const Production& prod = prods[prodIndex];
    QString result = prod.left + " -> ";
    if (prod.right.isEmpty() || (prod.right.size() == 1 && prod.right[0] == "ε")) {
        result += "ε";
    } else {
        result += QStringList(prod.right.toList()).join(" ");
    }
    return result;
}

QVector<ParseStep> LR1Parser::parse(const QVector<LexToken>& tokens) {
    QVector<ParseStep> steps;
    errorMessage.clear();
    
    // 状态栈和符号栈
    QStack<int> stateStack;
    QStack<QString> symbolStack;
    
    stateStack.push(0);  // 初始状态
    symbolStack.push("$");  // 栈底标记
    
    // 输入缓冲区（添加$结束符）
    QVector<QString> inputBuffer;
    for (const LexToken& token : tokens) {
        QString symbol = tokenToSymbol(token);
        inputBuffer.append(symbol);
    }
    inputBuffer.append("$");
    
    int inputIndex = 0;
    int stepNumber = 1;
    
    qDebug() << "=== 开始语法分析 ===";
    qDebug() << "输入符号数:" << inputBuffer.size();
    qDebug() << "输入符号序列:" << QStringList(inputBuffer.toList()).join(" ");
    
    while (true) {
        // 记录当前步骤
        ParseStep step;
        step.stepNumber = stepNumber++;
        
        // 构造栈内容显示
        QStringList stateList, symbolList;
        QStack<int> tempStateStack = stateStack;
        QStack<QString> tempSymbolStack = symbolStack;
        
        QVector<int> states;
        QVector<QString> symbols;
        while (!tempStateStack.isEmpty()) {
            states.prepend(tempStateStack.pop());
            symbols.prepend(tempSymbolStack.pop());
        }
        
        for (int s : states) {
            stateList.append(QString::number(s));
        }
        for (const QString& sym : symbols) {
            symbolList.append(sym);
        }
        
        step.stack = stateList.join(" ");
        step.symbols = symbolList.join(" ");
        
        // 构造剩余输入显示
        QStringList remainingInput;
        for (int i = inputIndex; i < inputBuffer.size(); i++) {
            remainingInput.append(inputBuffer[i]);
        }
        step.input = remainingInput.join(" ");
        
        // 当前状态和输入符号
        int currentState = stateStack.top();
        QString currentSymbol = inputBuffer[inputIndex];
        
        qDebug() << "\n=== 步骤" << step.stepNumber << "===";
        qDebug() << "状态栈:" << step.stack;
        qDebug() << "符号栈:" << step.symbols;
        qDebug() << "当前状态:" << currentState;
        qDebug() << "当前符号:" << currentSymbol;
        qDebug() << "剩余输入:" << step.input;
        
        // 查找ACTION表
        auto actionKey = qMakePair(currentState, currentSymbol);
        
        if (!parseTable.action.contains(actionKey)) {
            step.action = "ERROR: 没有对应的动作";
            step.production = "";
            steps.append(step);
            
            errorMessage = QString("语法错误：在状态%1遇到符号%2时没有对应的动作\n")
                .arg(currentState).arg(currentSymbol);
            
            qDebug() << "错误：状态" << currentState << "没有对应符号" << currentSymbol << "的动作";
            qDebug() << "该状态的ACTION表项：";
            for (auto it = parseTable.action.begin(); it != parseTable.action.end(); ++it) {
                if (it.key().first == currentState) {
                    qDebug() << "  符号\"" << it.key().second << "\" -> " << it.value().toString();
                }
            }
            
            errorMessage += "可用的输入符号：";
            QStringList availableSymbols;
            for (auto it = parseTable.action.begin(); it != parseTable.action.end(); ++it) {
                if (it.key().first == currentState) {
                    availableSymbols.append(it.key().second);
                }
            }
            errorMessage += availableSymbols.join(", ");
            
            break;
        }
        
        LR1Action action = parseTable.action[actionKey];
        
        if (action.type == LR1_SHIFT) {
            // 移进
            step.action = QString("移进到状态%1").arg(action.value);
            step.production = "";
            steps.append(step);
            
            qDebug() << "动作: SHIFT" << action.value;
            
            stateStack.push(action.value);
            symbolStack.push(currentSymbol);
            inputIndex++;
            
            qDebug() << "移进符号\"" << currentSymbol << "\"到状态" << action.value;
            
        } else if (action.type == LR1_REDUCE) {
            // 规约
            QVector<Production> prods = grammar.getProductions();
            
            if (action.value < 0 || action.value >= prods.size()) {
                errorMessage = QString("错误：产生式索引%1超出范围(0-%2)")
                    .arg(action.value).arg(prods.size() - 1);
                qDebug() << errorMessage;
                break;
            }
            
            const Production& prod = prods[action.value];
            QString prodStr = getProductionString(action.value);
            
            qDebug() << "动作: REDUCE by 产生式" << action.value;
            qDebug() << "产生式:" << prodStr;
            qDebug() << "左部:" << prod.left;
            qDebug() << "右部长度:" << prod.right.size();
    qDebug() << "右部符号:" << QStringList(prod.right.toList()).join(" ");
            
            step.action = QString("按产生式%1规约").arg(action.value);
            step.production = prodStr;
            steps.append(step);
            
            // 弹出右部长度个状态和符号
            int popCount = prod.right.size();
            if (prod.right.size() == 1 && (prod.right[0] == "ε" || prod.right[0] == "#")) {
                popCount = 0;
            }
            
            qDebug() << "需要弹出" << popCount << "个符号";
            
            QStringList poppedSymbols;
            for (int i = 0; i < popCount; i++) {
                if (stateStack.isEmpty() || symbolStack.isEmpty()) {
                    errorMessage = QString("错误：规约时栈为空(已弹出%1个，还需弹出%2个)")
                        .arg(i).arg(popCount - i);
                    qDebug() << errorMessage;
                    break;
                }
                stateStack.pop();
                QString sym = symbolStack.pop();
                poppedSymbols.prepend(sym);
            }
            qDebug() << "弹出的符号:" << poppedSymbols.join(" ");
            
            // 查GOTO表
            if (stateStack.isEmpty()) {
                errorMessage = "错误：规约后状态栈为空";
                qDebug() << errorMessage;
                break;
            }
            
            int gotoState = stateStack.top();
            auto gotoKey = qMakePair(gotoState, prod.left);
            
            qDebug() << "查找GOTO[" << gotoState << ", \"" << prod.left << "\"]";
            
            if (!parseTable.gotoTable.contains(gotoKey)) {
                errorMessage = QString("GOTO表错误：GOTO[%1, %2]不存在")
                    .arg(gotoState).arg(prod.left);
                qDebug() << errorMessage;
                qDebug() << "该状态的GOTO表项：";
                for (auto it = parseTable.gotoTable.begin(); it != parseTable.gotoTable.end(); ++it) {
                    if (it.key().first == gotoState) {
                        qDebug() << "  GOTO[" << gotoState << ", \"" << it.key().second << "\"] =" << it.value();
                    }
                }
                break;
            }
            
            int nextState = parseTable.gotoTable[gotoKey];
            
            // 压入左部符号和新状态
            symbolStack.push(prod.left);
            stateStack.push(nextState);
            
            qDebug() << "压入符号\"" << prod.left << "\"，新状态" << nextState;
            
        } else if (action.type == LR1_ACCEPT) {
            // 接受
            step.action = "接受";
            step.production = "";
            steps.append(step);
            
            qDebug() << "动作: ACCEPT";
            qDebug() << "语法分析成功！";
            break;
            
        } else {
            step.action = "ERROR: 未知动作";
            step.production = "";
            steps.append(step);
            
            errorMessage = "未知的分析动作";
            qDebug() << errorMessage;
            break;
        }
    }
    
    qDebug() << "=== 语法分析结束 ===";
    if (!errorMessage.isEmpty()) {
        qDebug() << "错误信息:" << errorMessage;
    }
    
    return steps;
}

QString LR1Parser::getErrorMessage() const {
    return errorMessage;
}
