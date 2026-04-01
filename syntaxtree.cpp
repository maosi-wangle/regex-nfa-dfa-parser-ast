/**********************************************************************
 * (1) 版权信息
 * Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
 *
 * (2) 文件基本信息
 * 文件名称：syntaxtree.cpp
 * 标识符：SCNU_CS_QLW_SYNTAXTREE_CPP_001
 * 摘要/模块功能说明：实现语法树构造与界面显示
 *
 * (3) 当前版本与作者信息
 * 当前版本号：V1.0.0
 * 作者/修改者：戚林伟
 * 完成日期：2025-12-10
 *
 * (4) 版本历史信息
 * V1.0.0 【2025-12-10】 戚林伟 - 初始版本，完成模块核心功能开发
 **********************************************************************/

#include "syntaxtree.h"
#include <QTreeWidgetItem>
#include <QDebug>

SyntaxTreeNode::SyntaxTreeNode(SyntaxNodeType t, const QString& lbl, const QString& val)
    : type(t), label(lbl), value(val) {}

SyntaxTreeNode::~SyntaxTreeNode() {
    for (SyntaxTreeNode* child : children) {
        delete child;
    }
    children.clear();
}

void SyntaxTreeNode::addChild(SyntaxTreeNode* child) {
    if (child) {
        children.append(child);
    }
}

QString SyntaxTreeNode::toText(int indent) const {
    QString prefix = QString("  ").repeated(indent);
    QString result = prefix + getDisplayText() + "\n";
    
    for (SyntaxTreeNode* child : children) {
        result += child->toText(indent + 1);
    }
    
    return result;
}

QString SyntaxTreeNode::getDisplayText() const {
    switch (type) {
        case NODE_PROGRAM:
            return "Program";
        case NODE_IF:
            return "if";
        case NODE_REPEAT:
            return "repeat";
        case NODE_READ:
            return value.isEmpty() ? "read" : QString("read(%1)").arg(value);
        case NODE_WRITE:
            return "write";
        case NODE_ASSIGN:
            return "assign (:=)";
        case NODE_OPERATOR:
            return label;
        case NODE_IDENTIFIER:
            return QString("id(%1)").arg(value);
        case NODE_CONSTANT:
            return QString("const(%1)").arg(value);
        default:
            return label;
    }
}

SyntaxTreeBuilder::SyntaxTreeBuilder(const Grammar& g) : grammar(g) {}

SyntaxNodeType SyntaxTreeBuilder::identifyNodeType(const QString& symbol, bool isTerminal) {
    if (isTerminal) {
        // 终结符
        if (symbol == "identifier") return NODE_IDENTIFIER;
        if (symbol == "number") return NODE_CONSTANT;
        if (symbol == "+" || symbol == "-" || symbol == "*" || symbol == "/" || 
            symbol == "%" || symbol == "^") return NODE_OPERATOR;
        if (symbol == "<" || symbol == ">" || symbol == "=" || 
            symbol == "<=" || symbol == ">=" || symbol == "<>") return NODE_OPERATOR;
        return NODE_TERMINAL;
    } else {
        // 非终结符
        if (symbol == "program" || symbol.endsWith("'")) return NODE_PROGRAM;
        if (symbol == "if-stmt") return NODE_IF;
        if (symbol == "repeat-stmt") return NODE_REPEAT;
        if (symbol == "read-stmt") return NODE_READ;
        if (symbol == "write-stmt") return NODE_WRITE;
        if (symbol == "assign-stmt") return NODE_ASSIGN;
        if (symbol.contains("exp") || symbol.contains("term") || 
            symbol.contains("factor")) return NODE_EXPRESSION;
        return NODE_NONTERMINAL;
    }
}

SyntaxTreeNode* SyntaxTreeBuilder::buildNodeFromProduction(const Production& prod,
                                                             QVector<SyntaxTreeNode*>& childNodes) {
    SyntaxNodeType nodeType = identifyNodeType(prod.left, false);
    SyntaxTreeNode* node = new SyntaxTreeNode(nodeType, prod.left);
    
    qDebug() << "构建节点: " << prod.left << "类型:" << nodeType << "子节点数:" << childNodes.size();
    
    // 根据产生式类型特殊处理
    if (nodeType == NODE_READ && childNodes.size() >= 2) {
        // read identifier -> read(identifier)
        if (childNodes[1] && childNodes[1]->type == NODE_IDENTIFIER) {
            node->value = childNodes[1]->value;
            qDebug() << "  READ节点，提取标识符值:" << node->value;
        }
        // 删除子节点（已经提取了值）
        for (SyntaxTreeNode* child : childNodes) {
            delete child;
        }
        childNodes.clear();
    } else if (nodeType == NODE_WRITE && childNodes.size() >= 2) {
        // write exp -> write节点，exp作为子节点
        if (childNodes[1]) {
            node->addChild(childNodes[1]);
            childNodes[1] = nullptr;  // 标记为已使用
            qDebug() << "  WRITE节点，添加表达式子节点";
        }
        // 删除其他子节点
        for (SyntaxTreeNode* child : childNodes) {
            if (child) delete child;
        }
        childNodes.clear();
    } else if (nodeType == NODE_IF) {
        // if exp then stmt-sequence [else stmt-sequence] end
        // 保留exp和stmt-sequence分支，跳过关键字
        for (int i = 0; i < childNodes.size(); i++) {
            SyntaxTreeNode* child = childNodes[i];
            if (!child) continue;
            
            // 跳过关键字节点（if, then, else, end）
            if (child->type == NODE_TERMINAL && 
                (child->label == "if" || child->label == "then" || 
                 child->label == "else" || child->label == "end")) {
                qDebug() << "  跳过关键字:" << child->label;
                continue;
            }
            
            // 保留表达式和语句节点
            node->addChild(child);
            childNodes[i] = nullptr;  // 标记为已使用
        }
        // 删除未使用的子节点
        for (SyntaxTreeNode* child : childNodes) {
            if (child) delete child;
        }
        childNodes.clear();
        qDebug() << "  IF节点，保留" << node->children.size() << "个子节点";
    } else if (nodeType == NODE_REPEAT) {
        // repeat stmt-sequence until exp
        // 保留stmt-sequence和exp，跳过关键字
        for (int i = 0; i < childNodes.size(); i++) {
            SyntaxTreeNode* child = childNodes[i];
            if (!child) continue;
            
            // 跳过关键字节点
            if (child->type == NODE_TERMINAL && 
                (child->label == "repeat" || child->label == "until")) {
                continue;
            }
            
            node->addChild(child);
            childNodes[i] = nullptr;
        }
        for (SyntaxTreeNode* child : childNodes) {
            if (child) delete child;
        }
        childNodes.clear();
    } else if (nodeType == NODE_OPERATOR && childNodes.size() >= 3) {
        // 二元运算符：left op right
        if (childNodes[0] && childNodes[1] && childNodes[2]) {
            node->label = childNodes[1]->label;
            node->addChild(childNodes[0]);
            node->addChild(childNodes[2]);
            childNodes[0] = nullptr;
            childNodes[2] = nullptr;
            qDebug() << "  运算符节点:" << node->label;
        }
        // 删除未使用的子节点
        for (SyntaxTreeNode* child : childNodes) {
            if (child) delete child;
        }
        childNodes.clear();
    } else if (prod.left == "stmt-sequence") {
        // stmt-sequence的特殊处理
        // stmt-sequence -> statement (单个语句)
        // stmt-sequence -> stmt-sequence ; statement (多个语句)
        
        // 只保留语句节点，跳过分号
        for (int i = 0; i < childNodes.size(); i++) {
            SyntaxTreeNode* child = childNodes[i];
            if (!child) continue;
            
            // 跳过分号
            if (child->type == NODE_TERMINAL && child->label == ";") {
                qDebug() << "  跳过分号";
                continue;
            }
            
            // 保留语句节点
            node->addChild(child);
            childNodes[i] = nullptr;
        }
        
        // 删除未使用的子节点
        for (SyntaxTreeNode* child : childNodes) {
            if (child) delete child;
        }
        childNodes.clear();
        qDebug() << "  stmt-sequence节点，保留" << node->children.size() << "个语句";
    } else {
        // 默认处理：添加所有非空子节点
        for (SyntaxTreeNode* child : childNodes) {
            if (child) {
                node->addChild(child);
            }
        }
        // 子节点已经添加到node，不需要删除
        childNodes.clear();
    }
    
    return optimizeTree(node);
}

bool SyntaxTreeBuilder::shouldOptimize(SyntaxTreeNode* node) {
    if (!node) return false;
    
    // 只有当节点恰好有1个子节点时才考虑优化
    if (node->children.size() != 1) {
        return false;
    }
    
    // statement -> xxx 这种单链可以优化
    if (node->label == "statement") {
        qDebug() << "优化节点: statement -> 提升子节点";
        return true;
    }
    
    // 表达式的中间节点也可以优化
    if (node->label.contains("simple-exp") || 
        node->label.contains("additive-exp") ||
        node->label == "term" ||
        node->label == "factor") {
        // 但如果子节点也是表达式，则可能需要保留运算符信息
        SyntaxTreeNode* child = node->children[0];
        if (child->type != NODE_OPERATOR) {
            qDebug() << "优化节点:" << node->label << "-> 提升子节点";
            return true;
        }
    }
    
    return false;
}

SyntaxTreeNode* SyntaxTreeBuilder::optimizeTree(SyntaxTreeNode* node) {
    if (!node) return nullptr;
    
    // 递归优化子节点
    for (int i = 0; i < node->children.size(); i++) {
        node->children[i] = optimizeTree(node->children[i]);
    }
    
    // 如果当前节点应该被优化掉
    if (shouldOptimize(node)) {
        SyntaxTreeNode* child = node->children[0];
        node->children.clear();  // 防止析构时删除子节点
        delete node;
        return child;
    }
    
    return node;
}

SyntaxTreeNode* SyntaxTreeBuilder::buildFromParseSteps(const QVector<ParseStep>& steps,
                                                         const QVector<LexToken>& tokens) {
    semanticStack.clear();
    int tokenIndex = 0;
    
    qDebug() << "=== 开始构建语法树 ===";
    qDebug() << "总步骤数:" << steps.size();
    qDebug() << "Token数:" << tokens.size();
    
    for (int stepIdx = 0; stepIdx < steps.size(); stepIdx++) {
        const ParseStep& step = steps[stepIdx];
        QString action = step.action;
        
        qDebug() << "\n步骤" << step.stepNumber << ":" << action;
        qDebug() << "  当前栈大小:" << semanticStack.size();
        
        if (action.contains("移进")) {
            // 移进：创建叶子节点
            if (tokenIndex < tokens.size()) {
                const LexToken& token = tokens[tokenIndex];
                
                SyntaxNodeType type = identifyNodeType(token.tokenName, true);
                SyntaxTreeNode* node = new SyntaxTreeNode(type, token.tokenName, token.lexeme);
                
                semanticStack.append(node);
                tokenIndex++;
                
                qDebug() << "  移进: 创建节点" << node->getDisplayText();
            }
        } else if (action.contains("规约")) {
            // 规约：从栈中弹出子节点，创建父节点
            if (step.production.isEmpty()) {
                qDebug() << "  跳过空产生式";
                continue;
            }
            
            // 解析产生式
            QStringList parts = step.production.split(" -> ");
            if (parts.size() != 2) {
                qDebug() << "  产生式格式错误:" << step.production;
                continue;
            }
            
            QString left = parts[0].trimmed();
            QString right = parts[1].trimmed();
            
            qDebug() << "  规约产生式:" << left << "->" << right;
            
            // 构造产生式对象
            Production prod;
            prod.left = left;
            
            if (right == "ε" || right == "#") {
                prod.right.append("ε");
            } else {
                prod.right = right.split(' ', Qt::SkipEmptyParts).toVector();
            }
            
            // 弹出右部对应数量的节点
            int popCount = prod.right.size();
            if (prod.right.size() == 1 && (prod.right[0] == "ε" || prod.right[0] == "#")) {
                popCount = 0;
            }
            
            qDebug() << "  需要弹出" << popCount << "个节点";
            
            if (popCount > semanticStack.size()) {
                qDebug() << "  错误：栈中节点不足！栈大小:" << semanticStack.size();
                // 清理栈
                for (SyntaxTreeNode* node : semanticStack) {
                    delete node;
                }
                semanticStack.clear();
                return nullptr;
            }
            
            QVector<SyntaxTreeNode*> childNodes;
            for (int i = 0; i < popCount; i++) {
                if (!semanticStack.isEmpty()) {
                    childNodes.prepend(semanticStack.takeLast());
                }
            }
            
            qDebug() << "  弹出" << childNodes.size() << "个节点";
            for (int i = 0; i < childNodes.size(); i++) {
                if (childNodes[i]) {
                    qDebug() << "    [" << i << "]" << childNodes[i]->getDisplayText();
                }
            }
            
            // 创建新节点
            SyntaxTreeNode* newNode = buildNodeFromProduction(prod, childNodes);
            
            if (newNode) {
                semanticStack.append(newNode);
                qDebug() << "  压入新节点:" << newNode->getDisplayText() << "，子节点数:" << newNode->children.size();
            } else {
                qDebug() << "  警告：创建节点失败";
            }
        } else if (action == "接受") {
            qDebug() << "  接受: 语法树构建完成";
            break;
        }
    }
    
    // 返回根节点
    if (!semanticStack.isEmpty()) {
        SyntaxTreeNode* root = semanticStack.last();
        qDebug() << "\n=== 语法树构建完成 ===";
        qDebug() << "根节点:" << root->getDisplayText();
        qDebug() << "子节点数:" << root->children.size();
        return root;
    }
    
    qDebug() << "\n=== 警告: 语法树构建失败，栈为空 ===";
    return nullptr;
}

SyntaxTreeNode* SyntaxTreeBuilder::buildAstFromParseTree(SyntaxTreeNode* root) {
    if (!root) return nullptr;
    if (root->label == "program" && !root->children.isEmpty()) {
        return buildExpressionAst(root->children[0]);
    }
    return buildExpressionAst(root);
}

SyntaxTreeNode* SyntaxTreeBuilder::buildExpressionAst(SyntaxTreeNode* node) {
    if (!node) return nullptr;
    
    qDebug() << "buildExpressionAst: Processing node" << node->label << "with" << node->children.size() << "children";
    
    // Handle E (Expression) productions
    // E -> E + T | T
    if (node->label == "E" || node->label == "E'") {
        if (node->children.size() == 3) {
            // E -> E + T (binary operation)
            SyntaxTreeNode* left = buildExpressionAst(node->children[0]);
            SyntaxTreeNode* right = buildExpressionAst(node->children[2]);
            
            // Get operator symbol
            QString opSymbol = node->children[1]->label;
            if (node->children[1]->value.isEmpty() == false) {
                opSymbol = node->children[1]->value;
            }
            
            qDebug() << "  Creating operator node:" << opSymbol;
            SyntaxTreeNode* opNode = new SyntaxTreeNode(NODE_OPERATOR, opSymbol);
            opNode->addChild(left);
            opNode->addChild(right);
            return opNode;
        } else if (node->children.size() == 1) {
            // E -> T (pass through)
            return buildExpressionAst(node->children[0]);
        }
    }
    
    // Handle T (Term) productions
    // T -> T * F | F
    if (node->label == "T") {
        if (node->children.size() == 3) {
            // T -> T * F (binary operation)
            SyntaxTreeNode* left = buildExpressionAst(node->children[0]);
            SyntaxTreeNode* right = buildExpressionAst(node->children[2]);
            
            // Get operator symbol
            QString opSymbol = node->children[1]->label;
            if (node->children[1]->value.isEmpty() == false) {
                opSymbol = node->children[1]->value;
            }
            
            qDebug() << "  Creating operator node:" << opSymbol;
            SyntaxTreeNode* opNode = new SyntaxTreeNode(NODE_OPERATOR, opSymbol);
            opNode->addChild(left);
            opNode->addChild(right);
            return opNode;
        } else if (node->children.size() == 1) {
            // T -> F (pass through)
            return buildExpressionAst(node->children[0]);
        }
    }
    
    // Handle F (Factor) productions
    // F -> ( E ) | _NUM100 | _ID101
    if (node->label == "F") {
        if (node->children.size() == 3) {
            // F -> ( E ) (parenthesized expression)
            if (node->children[0] && (node->children[0]->label == "(" || node->children[0]->value == "(") &&
                node->children[2] && (node->children[2]->label == ")" || node->children[2]->value == ")")) {
                qDebug() << "  Skipping parentheses";
                return buildExpressionAst(node->children[1]);
            }
        } else if (node->children.size() == 1 && node->children[0]) {
            // F -> terminal (number or identifier)
            return buildExpressionAst(node->children[0]);
        }
    }
    
    // Handle terminal nodes (leaf nodes)
    if (node->type == NODE_IDENTIFIER) {
        qDebug() << "  Creating identifier leaf:" << node->value;
        return new SyntaxTreeNode(NODE_IDENTIFIER, "id", node->value);
    }
    
    if (node->type == NODE_CONSTANT) {
        qDebug() << "  Creating constant leaf:" << node->value;
        return new SyntaxTreeNode(NODE_CONSTANT, "num", node->value);
    }
    
    // Check by label for terminals
    if (node->label == "_NUM100" || node->label == "num" || node->label == "number") {
        qDebug() << "  Creating constant leaf by label:" << node->value;
        return new SyntaxTreeNode(NODE_CONSTANT, "num", node->value);
    }
    
    if (node->label == "_ID101" || node->label == "id" || node->label == "identifier") {
        qDebug() << "  Creating identifier leaf by label:" << node->value;
        return new SyntaxTreeNode(NODE_IDENTIFIER, "id", node->value);
    }
    
    // Default: recursively process children
    qDebug() << "  Default processing for" << node->label;
    if (node->children.size() == 1) {
        // Single child: pass through
        return buildExpressionAst(node->children[0]);
    }
    
    // Multiple children: create copy with transformed children
    SyntaxTreeNode* copy = new SyntaxTreeNode(node->type, node->label, node->value);
    for (SyntaxTreeNode* child : node->children) {
        SyntaxTreeNode* childCopy = buildExpressionAst(child);
        if (childCopy) {
            copy->addChild(childCopy);
        }
    }
    return copy;
}

void SyntaxTreeBuilder::addTreeItem(QTreeWidgetItem* parent, SyntaxTreeNode* node) {
    if (!node) return;
    
    QTreeWidgetItem* item = new QTreeWidgetItem();
    item->setText(0, node->getDisplayText());
    
    // 设置不同类型节点的颜色
    switch (node->type) {
        case NODE_PROGRAM:
            item->setForeground(0, QColor(0, 0, 139));  // 深蓝色
            break;
        case NODE_IF:
        case NODE_REPEAT:
            item->setForeground(0, QColor(139, 0, 139));  // 紫色
            break;
        case NODE_READ:
        case NODE_WRITE:
        case NODE_ASSIGN:
            item->setForeground(0, QColor(0, 100, 0));  // 深绿色
            break;
        case NODE_OPERATOR:
            item->setForeground(0, QColor(255, 140, 0));  // 橙色
            break;
        case NODE_IDENTIFIER:
            item->setForeground(0, QColor(0, 128, 128));  // 青色
            break;
        case NODE_CONSTANT:
            item->setForeground(0, QColor(178, 34, 34));  // 红色
            break;
        default:
            break;
    }
    
    if (parent) {
        parent->addChild(item);
    }
    
    // 递归添加子节点
    for (SyntaxTreeNode* child : node->children) {
        addTreeItem(item, child);
    }
    
    // 默认展开所有节点
    item->setExpanded(true);
}

void SyntaxTreeBuilder::displayInTreeWidget(QTreeWidget* treeWidget, SyntaxTreeNode* root) {
    treeWidget->clear();
    
    if (!root) return;
    
    treeWidget->setHeaderLabel("语法树");
    
    QTreeWidgetItem* rootItem = new QTreeWidgetItem();
    rootItem->setText(0, root->getDisplayText());
    rootItem->setForeground(0, QColor(0, 0, 139));
    treeWidget->addTopLevelItem(rootItem);
    rootItem->setExpanded(true);
    
    // 添加子节点
    for (SyntaxTreeNode* child : root->children) {
        addTreeItem(rootItem, child);
    }
    
    // 展开所有节点
    treeWidget->expandAll();
}
