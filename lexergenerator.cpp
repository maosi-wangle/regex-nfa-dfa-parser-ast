/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：lexergenerator.cpp
 * 标识符：SCNU_CS_QLW_LEXERGEN_CPP_001
 * 摘要/模块功能说明：实现词法分析器代码生成，将最小化 DFA 转为 C++ 源码
 *
 * (3) 当前版本与作者信息
 * 当前版本号：V1.0.0
 * 作者/修改者：戚林伟
 * 完成日期：2025-12-10
 *
 * (4) 版本历史信息
 * V1.0.0 【2025-12-10】 戚林伟 - 初始版本，完成模块核心功能开发
 **********************************************************************/

#include "lexergenerator.h"
#include <QTextStream>
#include <QDebug>
#include <QRegularExpression>

/******************************************************************************
 * 函数名称: LexerGenerator::LexerGenerator
 * 函数功能: LexerGenerator类的构造函数,初始化代码生成器
 * 输入参数: 无
 * 输出参数: 无
 * 返 回 值: 无
 * 调用说明: 创建LexerGenerator对象时自动调用
 ******************************************************************************/
LexerGenerator::LexerGenerator() {}

/******************************************************************************
 * 函数名称: LexerGenerator::charToString
 * 函数功能: 将单个字符转换为C++源代码中的字符常量表示
 * 输入参数: c - 待转换的字符
 * 输出参数: 无
 * 返 回 值: QString - 字符的C++字面量表示(如'a'或'\n')
 * 调用说明: 处理特殊字符(空格、换行、制表符)和不可打印字符
 *          用于生成状态转换代码中的字符比较条件
 ******************************************************************************/
QString LexerGenerator::charToString(QChar c) {
    // 普通可打印字符(非特殊字符)
    if (c.isPrint() && c != '\\' && c != '\'' && c != '"') {
        return QString("'%1'").arg(c);
    }
    
    // 特殊字符的转义表示
    switch (c.unicode()) {
        case '\n': return "'\\n'";   // 换行符
        case '\r': return "'\\r'";   // 回车符
        case '\t': return "'\\t'";   // 制表符
        case '\\': return "'\\\\'";  // 反斜杠
        case '\'': return "'\\''";   // 单引号
        case '"': return "'\\\"'";   // 双引号
        case ' ': return "' '";      // 空格
        default: return QString::number(c.unicode());  // 其他字符用Unicode码点
    }
}

/******************************************************************************
 * 函数名称: LexerGenerator::generateHeader
 * 函数功能: 生成词法分析器源文件的头部(包含文件说明和必要的头文件包含)
 * 输入参数: 无
 * 输出参数: 无
 * 返 回 值: QString - 头部代码字符串
 * 调用说明: 包含iostream、fstream、string、cctype、map、vector等标准库
 ******************************************************************************/
QString LexerGenerator::generateHeader() {
    return R"(// Auto-generated lexer

#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <map>
#include <vector>

using namespace std;

)";
}

/******************************************************************************
 * 函数名称: LexerGenerator::detectCommentConfig
 * 函数功能: 检测源语言的注释配置,判断支持哪些类型的注释
 * 输入参数: tokens - Token信息向量,包含所有Token定义
 * 输出参数: 无
 * 返 回 值: CommentConfig - 注释配置结构,标记支持的注释类型
 * 调用说明: 分析Token定义来确定注释风格:
 *          1. 如果花括号{}被定义为符号,则不是TINY语言,使用C风格注释
 *          2. 如果花括号未被定义为符号,可能是TINY语言,支持{...}注释
 *          3. 默认支持C单行注释(//)和多行注释
 ******************************************************************************/
CommentConfig LexerGenerator::detectCommentConfig(const QVector<TokenInfo>& tokens) {
    CommentConfig config;
    config.hasCStyleSingleLine = false;
    config.hasCStyleMultiLine = false;
    config.hasTinyStyleBrace = false;
    
    // 检查是否有花括号被定义为符号
    bool hasBraceSymbol = false;
    
    // 遍历所有Token,查找花括号符号
    for (const TokenInfo& token : tokens) {
        if (token.isMultiSymbol) {
            for (const QString& symbol : token.symbols) {
                if (symbol == "{" || symbol == "}") {
                    hasBraceSymbol = true;
                    qDebug() << "检测到花括号符号定义，不使用TINY风格注释";
                    break;
                }
            }
        }
    }
    
    // 如果没有定义花括号为符号，则可能是TINY语言（花括号用于注释）
    if (!hasBraceSymbol) {
        config.hasTinyStyleBrace = true;
        qDebug() << "未检测到花括号符号定义，启用TINY风格 {...} 注释";
    }
    
    // 默认支持C风格注释（适用于Mini-C等语言）
    config.hasCStyleSingleLine = true;
    config.hasCStyleMultiLine = true;
    
    qDebug() << "注释配置:";
    qDebug() << "  C单行注释(//):" << config.hasCStyleSingleLine;
    qDebug() << "  C多行注释:" << config.hasCStyleMultiLine;
    qDebug() << "  TINY注释({...}):" << config.hasTinyStyleBrace;
    
    return config;
}

/******************************************************************************
 * 函数名称: LexerGenerator::generateCommentSkipCode
 * 函数功能: 根据注释配置生成跳过注释的C++代码
 * 输入参数: commentCfg - 注释配置结构
 * 输出参数: 无
 * 返 回 值: QString - 注释跳过代码字符串
 * 调用说明: 根据配置动态生成对应的注释跳过逻辑:
 *          - C单行注释: 以双斜杠开始到行尾
 *          - C多行注释: 以斜杠星号开始到星号斜杠结束
 *          - TINY注释: 使用花括号包围的块
 *          代码中包含适当的循环和条件判断,处理各种注释嵌套情况
 ******************************************************************************/
QString LexerGenerator::generateCommentSkipCode(const CommentConfig& commentCfg) {
    QString code;
    QTextStream out(&code);
    
    // 只有配置了注释类型才生成跳过代码
    if (commentCfg.hasCStyleSingleLine || commentCfg.hasCStyleMultiLine || commentCfg.hasTinyStyleBrace) {
        out << "        // 跳过注释\n";
        
        // 根据配置决定循环条件
        if (commentCfg.hasTinyStyleBrace) {
            // TINY风格：{...} 或 C风格
            out << "        while (peek() == '/' || peek() == '{') {\n";
        } else {
            // 仅C风格
            out << "        while (peek() == '/') {\n";
        }
        
        // 检查是否是注释开始
        out << "            if (peek() == '/' && pos + 1 < input.length()) {\n";
        
        // 生成C单行注释跳过代码
        if (commentCfg.hasCStyleSingleLine) {
            out << "                if (input[pos + 1] == '/') {\n";
            out << "                    // 单行注释 //\n";
            out << "                    while (peek() != '\\n' && peek() != '\\0') advance();\n";
            out << "                    while (isspace(peek())) advance();\n";
            out << "                }";
        }
        
        // 生成C多行注释跳过代码
        if (commentCfg.hasCStyleMultiLine) {
            if (commentCfg.hasCStyleSingleLine) {
                out << " else ";  // 与单行注释连接
            } else {
                out << "                ";
            }
            out << "if (input[pos + 1] == '*') {\n";
            out << "                    // 多行注释 /* */\n";
            out << "                    advance(); advance();\n";
            out << "                    while (true) {\n";
            out << "                        if (peek() == '\\0') break;\n";  // 到达文件末尾
            out << "                        if (peek() == '*' && pos + 1 < input.length() && input[pos + 1] == '/') {\n";
            out << "                            advance(); advance(); break;\n";  // 找到注释结束符
            out << "                        }\n";
            out << "                        advance();\n";
            out << "                    }\n";
            out << "                    while (isspace(peek())) advance();\n";
            out << "                }";
        }
        
        out << " else break;\n";  // 不是注释,跳出循环
        out << "            }";
        
        // 生成TINY风格注释跳过代码
        if (commentCfg.hasTinyStyleBrace) {
            out << " else if (peek() == '{') {\n";
            out << "                // TINY风格注释 {...}\n";
            out << "                advance();\n";
            out << "                while (peek() != '}' && peek() != '\\0') advance();\n";  // 找到右花括号或文件末尾
            out << "                if (peek() == '}') advance();\n";  // 跳过右花括号
            out << "                while (isspace(peek())) advance();\n";
            out << "            }";
        }
        
        out << " else break;\n";  // 不是注释,跳出循环
        out << "        }\n\n";
    }
    
    return code;
}

/******************************************************************************
 * 函数名称: LexerGenerator::generateTokenRecognition
 * 函数功能: 生成Token识别相关的代码,包括Token结构定义、常量定义和识别函数
 * 输入参数: tokens - Token信息向量
 * 输出参数: 无
 * 返 回 值: QString - Token识别代码字符串
 * 调用说明: 生成内容包括:
 *          1. Token结构体(type, lexeme, line, column)
 *          2. TokenCode命名空间(所有Token类型常量)
 *          3. Lexer类的辅助函数(peek, advance)
 *          4. recognizeKeyword函数(关键字识别)
 *          5. recognizeSymbol函数(符号识别)
 *          特别处理多符号Token和特殊Token(ID, NUM, WHITESPACE等)
 ******************************************************************************/
QString LexerGenerator::generateTokenRecognition(const QVector<TokenInfo>& tokens) {
    QString code;
    QTextStream out(&code);
    
    // ===== Token struct =====
    out << "// Token\n";
    out << "struct Token {\n";
    out << "    int type;\n";
    out << "    string lexeme;\n";
    out << "    int line;\n";
    out << "    int column;\n";
    out << "};\n\n";
    
    // ===== Token code constants =====
    out << "// Token codes\n";
    out << "namespace TokenCode {\n";
    out << "    const int ERROR = -1;\n";         // 错误Token
    out << "    const int END_OF_FILE = -2;\n\n";  // 文件结束标记
    
    // 用于存储关键字、符号等的映射表
    QMap<QString, int> keywordMap;           // 关键字名称 -> Token编码
    QMap<QString, QPair<int, QString>> symbolMap;  // 符号 -> (编码, 常量名)
    int whitespaceCode = 0;
    int commentCode = 0;
    bool hasWhitespace = false;
    bool hasComment = false;
    
    // 遍历所有Token,生成对应的常量定义
    for (const TokenInfo& token : tokens) {
        QString tokenName = token.name;
        
        // 移除前导下划线
        if (tokenName.startsWith("_")) {
            tokenName = tokenName.mid(1);
        }
        
        // 提取基本名称(移除编码和S后缀)
        QString baseName = tokenName;
        baseName.remove(QRegularExpression("\\d+S?$"));
        
        if (token.isMultiSymbol) {
            // 处理多符号规则(如SYMBOLS300S = + | - | * | /)
            int currentCode = token.baseCode;
            for (const QString& symbol : token.symbols) {
                QString constName = "SYM_" + QString::number(currentCode);
                out << "    const int " << constName << " = " << currentCode << ";  // " << symbol << "\n";
                symbolMap[symbol] = qMakePair(currentCode, constName);
                currentCode++;
            }
        } else {
            // 处理单个Token
            if (baseName == "ID") {
                // 标识符
                out << "    const int ID = " << token.baseCode << ";\n";
            } else if (baseName == "NUM") {
                // 数字
                out << "    const int NUM = " << token.baseCode << ";\n";
            } else if (baseName.toUpper() == "WHITESPACE") {
                // 空白字符
                whitespaceCode = token.baseCode;
                hasWhitespace = true;
                out << "    const int WHITESPACE = " << whitespaceCode << ";\n";
            } else if (baseName.toUpper() == "COMMENT") {
                // 注释
                commentCode = token.baseCode;
                hasComment = true;
                out << "    const int COMMENT = " << commentCode << ";\n";
            } else if (baseName.toUpper() == "INCREMENT") {
                // 自增运算符
                out << "    const int INCREMENT = " << token.baseCode << ";\n";
                symbolMap["++"] = QPair<int, QString>(token.baseCode, QString("INCREMENT"));
            } else if (baseName.toUpper() == "DECREMENT") {
                // 自减运算符
                out << "    const int DECREMENT = " << token.baseCode << ";\n";
                symbolMap["--"] = QPair<int, QString>(token.baseCode, QString("DECREMENT"));
            } else {
                // 关键字
                QString constName = baseName.toUpper();
                out << "    const int " << constName << " = " << token.baseCode << ";\n";
                keywordMap[baseName.toLower()] = token.baseCode;
            }
        }
    }
    
    // 如果没有定义WHITESPACE和COMMENT,提供默认值
    if (!hasWhitespace) {
        out << "    const int WHITESPACE = 0;\n";
    }
    if (!hasComment) {
        out << "    const int COMMENT = 0;\n";
    }
    
    out << "}\n\n";
    
    // ===== 生成词法分析器类的私有辅助函数 =====
    out << "// Lexer (switch-case state machine)\n";
    out << "class Lexer {\n";
    out << "private:\n";
    out << "    string input;\n";          // 输入源代码
    out << "    size_t pos;\n";            // 当前读取位置
    out << "    int line;\n";              // 当前行号
    out << "    int column;\n";            // 当前列号
    out << "    \n";
    
    // peek函数:查看当前字符但不移动位置
    out << "    char peek() {\n";
    out << "        if (pos >= input.length()) return '\\0';\n";
    out << "        return input[pos];\n";
    out << "    }\n";
    out << "    \n";
    
    // advance函数:读取当前字符并移动位置,更新行列号
    out << "    char advance() {\n";
    out << "        if (pos >= input.length()) return '\\0';\n";
    out << "        char c = input[pos++];\n";
    out << "        if (c == '\\n') {\n";
    out << "            line++;\n";
    out << "            column = 1;\n";
    out << "        } else {\n";
    out << "            column++;\n";
    out << "        }\n";
    out << "        return c;\n";
    out << "    }\n\n";
    
    // ===== 生成关键字识别函数 =====
    out << "    int recognizeKeyword(const string& lexeme) {\n";
    out << "        string lower = lexeme;\n";
    out << "        for (char& c : lower) c = tolower(c);\n";  // 转换为小写(不区分大小写)
    
    // 按字母顺序生成关键字判断
    QList<QString> keywords = keywordMap.keys();
    std::sort(keywords.begin(), keywords.end());
    
    for (const QString& keyword : keywords) {
        int code = keywordMap[keyword];
        QString constName = keyword.toUpper();
        out << "        if (lower == \"" << keyword << "\") return TokenCode::" << constName << ";\n";
    }
    
    out << "        return TokenCode::ID;\n";  // 不是关键字,返回标识符
    out << "    }\n\n";
    
    // ===== 生成符号识别函数 =====
    out << "    int recognizeSymbol(const string& lexeme) {\n";
    
    // 按符号长度和字母顺序排序(优先匹配长符号,如++、--)
    QList<QString> symbolKeys = symbolMap.keys();
    std::sort(symbolKeys.begin(), symbolKeys.end(), 
              [](const QString& a, const QString& b) {
                  if (a.length() != b.length()) {
                      return a.length() > b.length();  // 长度降序
                  }
                  return a < b;  // 字母升序
              });
    
    // 生成符号匹配代码
    for (const QString& symbol : symbolKeys) {
        auto pair = symbolMap[symbol];
        QString constName = pair.second;
        
        // 转义特殊字符
        QString escapedSymbol = symbol;
        escapedSymbol.replace("\\", "\\\\");
        escapedSymbol.replace("\"", "\\\"");
        
        out << "        if (lexeme == \"" << escapedSymbol << "\") return TokenCode::" << constName << ";\n";
    }
    
    out << "        return TokenCode::ERROR;\n";  // 无法识别的符号
    out << "    }\n\n";
    
    return code;
}

/******************************************************************************
 * 函数名称: LexerGenerator::generateStateMachine
 * 函数功能: 生成基于DFA的状态机代码,实现词法分析的核心逻辑
 * 输入参数: dfa - 最小化DFA
 *          commentCfg - 注释配置
 * 输出参数: 无
 * 返 回 值: QString - 状态机代码字符串
 * 调用说明: 使用Switch-Case语句实现状态转换
 *          采用最长匹配策略,记录最后一个接受状态
 *          包含以下主要功能:
 *          1. isAcceptState函数:判断状态是否为接受状态
 *          2. getToken函数:读取下一个Token
 *          3. tokenize函数:读取所有Token
 *          状态机在无法继续转换时回退到最后的接受状态
 ******************************************************************************/
QString LexerGenerator::generateStateMachine(const DFA& dfa, const CommentConfig& commentCfg) {
    QString code;
    QTextStream out(&code);
    
    // 获取所有状态ID并排序
    QList<int> stateIds = dfa.states.keys();
    std::sort(stateIds.begin(), stateIds.end());
    
    // ===== 生成接受状态判断函数 =====
    out << "    bool isAcceptState(int state) {\n";
    out << "        switch (state) {\n";
    
    // 列出所有接受状态
    for (int stateId : stateIds) {
        if (dfa.states[stateId].isAccepting) {
            out << "            case " << stateId << ": return true;\n";
        }
    }
    
    out << "            default: return false;\n";
    out << "        }\n";
    out << "    }\n\n";
    
    // ===== 生成公有成员函数 =====
    out << "public:\n";
    out << "    Lexer(const string& source) : input(source), pos(0), line(1), column(1) {}\n\n";
    
    // ===== 生成getToken()主函数 =====
    out << "    Token getToken() {\n";
    
    // 跳过空白字符
    out << "        // 跳过空白\n";
    out << "        while (isspace(peek())) advance();\n\n";
    
    // 动态生成注释跳过代码
    out << generateCommentSkipCode(commentCfg);
    
    // 检查文件结束
    out << "        if (peek() == '\\0') return {TokenCode::END_OF_FILE, \"\", line, column};\n\n";
    
    // 初始化状态机变量
    out << "        int startLine = line;\n";
    out << "        int startColumn = column;\n";
    out << "        string lexeme;\n";                    // 当前读取的词素
    out << "        int state = " << dfa.startState << ";\n";  // 当前状态
    out << "        int lastAcceptState = -1;\n";         // 最后一个接受状态
    out << "        size_t lastAcceptPos = pos;\n";        // 最后接受状态的位置
    out << "        string lastAcceptLexeme;\n";           // 最后接受状态的词素
    out << "        bool done = false;\n\n";
    
    // ===== 状态机主循环 =====
    out << "        while (!done) {\n";
    out << "            char c = peek();\n";
    out << "            \n";
    
    // 检查当前状态是否是接受状态(最长匹配策略)
    out << "            // 检查当前状态是否是接受状态\n";
    out << "            if (isAcceptState(state)) {\n";
    out << "                lastAcceptState = state;\n";
    out << "                lastAcceptPos = pos;\n";
    out << "                lastAcceptLexeme = lexeme;\n";
    out << "            }\n\n";
    
    // 检查是否到达文件末尾
    out << "            if (c == '\\0') {\n";
    out << "                done = true;\n";
    out << "            } else {\n";
    
    // 状态转换逻辑(Switch-Case实现)
    out << "                int nextState = -1;\n";
    out << "                switch (state) {\n";
    
    // ===== 为每个状态生成case语句 =====
    for (int stateId : stateIds) {
        const DFAState& state = dfa.states[stateId];
        
        out << "                    case " << stateId << ":\n";
        
        // 如果该状态没有任何转换,直接结束
        if (state.transitions.isEmpty()) {
            out << "                        done = true;\n";
            out << "                        break;\n";
            continue;
        }
        
        // 按目标状态分组字符转换(优化代码生成)
        QMap<int, QVector<QChar>> targetToChars;
        for (auto it = state.transitions.begin(); it != state.transitions.end(); ++it) {
            targetToChars[it.value()].append(it.key());
        }
        
        // 按目标状态ID排序
        QList<int> targets = targetToChars.keys();
        std::sort(targets.begin(), targets.end());
        
        // 生成字符判断条件
        bool firstCondition = true;
        for (int target : targets) {
            QVector<QChar>& chars = targetToChars[target];
            std::sort(chars.begin(), chars.end());
            
            if (!firstCondition) {
                out << " else ";
            } else {
                out << "                        ";
                firstCondition = false;
            }
            
            // 生成字符匹配条件(c == 'a' || c == 'b' || ...)
            out << "if (";
            for (int i = 0; i < chars.size(); i++) {
                if (i > 0) out << " || ";
                out << "c == " << charToString(chars[i]);
            }
            out << ") {\n";
            out << "                            nextState = " << target << ";\n";
            out << "                        }\n";
        }
        
        // 没有匹配的字符,结束状态机
        out << " else {\n";
        out << "                            done = true;\n";
        out << "                        }\n";
        out << "                        break;\n";
    }
    
    out << "                    default:\n";
    out << "                        done = true;\n";
    out << "                        break;\n";
    out << "                }\n\n";
    
    // 如果找到下一个状态,继续读取
    out << "                if (nextState != -1) {\n";
    out << "                    state = nextState;\n";
    out << "                    lexeme += advance();\n";
    out << "                }\n";
    out << "            }\n";
    out << "        }\n\n";
    
    // ===== 处理循环结束后的状态 =====
    out << "        // 检查循环结束时的状态\n";
    out << "        if (isAcceptState(state)) {\n";
    out << "            lastAcceptState = state;\n";
    out << "            lastAcceptPos = pos;\n";
    out << "            lastAcceptLexeme = lexeme;\n";
    out << "        }\n\n";
    
    // ===== 根据最后接受状态返回Token =====
    out << "        if (lastAcceptState != -1) {\n";
    out << "            pos = lastAcceptPos;\n";  // 回退到最后接受位置
    out << "            lexeme = lastAcceptLexeme;\n";
    out << "            int type = TokenCode::ERROR;\n";
    
    // 根据词素判断Token类型
    out << "            if (!lexeme.empty()) {\n";
    out << "                if (isalpha(lexeme[0]) || lexeme[0] == '_') {\n";
    out << "                    type = recognizeKeyword(lexeme);\n";  // 字母开头:关键字或标识符
    out << "                } else if (isdigit(lexeme[0])) {\n";
    out << "                    type = TokenCode::NUM;\n";  // 数字开头:数字常量
    out << "                } else {\n";
    out << "                    type = recognizeSymbol(lexeme);\n";  // 其他:符号
    out << "                }\n";
    out << "            }\n";
    out << "            return {type, lexeme, startLine, startColumn};\n";
    out << "        }\n\n";
    
    // ===== 无法识别的字符,跳过单个字符继续 =====
    out << "        // 无法识别的字符，跳过单个字符\n";
    out << "        lexeme = \"\";\n";
    out << "        lexeme += advance();\n";
    out << "        return {TokenCode::ERROR, lexeme, startLine, startColumn};\n";
    out << "    }\n\n";
    
    // ===== 生成tokenize函数:读取所有Token =====
    out << "    vector<Token> tokenize() {\n";
    out << "        vector<Token> tokens;\n";
    out << "        while (true) {\n";
    out << "            Token token = getToken();\n";
    out << "            if (token.type == TokenCode::END_OF_FILE) break;\n";
    
    // 过滤空白和注释Token
    out << "            if (token.type != TokenCode::WHITESPACE && token.type != TokenCode::COMMENT) {\n";
    out << "                tokens.push_back(token);\n";
    out << "            }\n";
    out << "        }\n";
    out << "        return tokens;\n";
    out << "    }\n";
    out << "};\n\n";
    
    return code;
}

/******************************************************************************
 * 函数名称: LexerGenerator::generateMainFunction
 * 函数功能: 生成词法分析器的main函数,处理文件I/O和程序入口逻辑
 * 输入参数: 无
 * 输出参数: 无
 * 返 回 值: QString - main函数代码字符串
 * 调用说明: main函数功能:
 *          1. 检查命令行参数(需要输入文件和输出文件)
 *          2. 读取输入源文件
 *          3. 调用词法分析器进行分析
 *          4. 将结果写入.lex文件
 *          输出格式: 每行一个Token(词素 编码)
 ******************************************************************************/
QString LexerGenerator::generateMainFunction() {
    return R"(// Entry point
int main(int argc, char* argv[]) {
    if (argc != 3) {
        cerr << "Usage: " << argv[0] << " <input_file> <output.lex>" << endl;
        return 1;
    }
    
    ifstream inputFile(argv[1]);
    if (!inputFile) {
        cerr << "Error: cannot open input file " << argv[1] << endl;
        return 1;
    }
    
    string source((istreambuf_iterator<char>(inputFile)),
                  istreambuf_iterator<char>());
    inputFile.close();
    
    Lexer lexer(source);
    vector<Token> tokens = lexer.tokenize();
    
    ofstream outputFile(argv[2]);
    if (!outputFile) {
        cerr << "Error: cannot create output file " << argv[2] << endl;
        return 1;
    }
    
    for (const Token& token : tokens) {
        outputFile << token.lexeme << " " << token.type << endl;
    }
    
    outputFile.close();
    
    cout << "Lexing finished! Saved to " << argv[2] << endl;
    return 0;
}
)";
}

/******************************************************************************
 * 函数名称: LexerGenerator::generateLexer
 * 函数功能: 生成完整的词法分析器C++源代码(主入口函数)
 * 输入参数: dfa - 最小化DFA
 *          tokens - Token信息向量
 * 输出参数: 无
 * 返 回 值: QString - 完整的词法分析器源代码
 * 调用说明: 这是对外的主要接口,整合所有代码生成步骤:
 *          1. 检测注释配置
 *          2. 生成文件头部
 *          3. 生成Token识别代码
 *          4. 生成状态机代码
 *          5. 生成主函数
 *          生成的代码使用Switch-Case状态机实现DFA
 ******************************************************************************/
QString LexerGenerator::generateLexer(const DFA& dfa, const QVector<TokenInfo>& tokens) {
    QString code;
    
    qDebug() << "=== 开始生成词法分析器（Switch-Case状态机法）===";
    qDebug() << "DFA状态数:" << dfa.states.size();
    qDebug() << "Token数量:" << tokens.size();
    
    // 检测注释配置(判断源语言注释风格)
    CommentConfig commentCfg = detectCommentConfig(tokens);
    
    // 按顺序组装各部分代码
    code += generateHeader();                              // 头文件和说明
    code += "\n";
    code += generateTokenRecognition(tokens);              // Token定义和识别函数
    code += "\n";
    code += generateStateMachine(dfa, commentCfg);         // DFA状态机
    code += "\n";
    code += generateMainFunction();                        // 主函数
    
    return code;
}
