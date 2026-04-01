/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QTabWidget *mainTabWidget;
    QWidget *part1Tab;
    QHBoxLayout *horizontalLayout_part1;
    QSplitter *splitter_part1;
    QWidget *leftPanel_part1;
    QVBoxLayout *verticalLayout_part1_left;
    QLabel *label;
    QHBoxLayout *fileOperationLayout;
    QPushButton *openFileButton;
    QPushButton *saveFileButton;
    QSpacerItem *fileOperationSpacer;
    QTextEdit *regexInput;
    QHBoxLayout *horizontalLayout;
    QPushButton *buildNFAButton;
    QPushButton *viewLexButton;
    QPushButton *clearButton;
    QSpacerItem *horizontalSpacer;
    QPushButton *loadTinyButton;
    QLabel *currentRuleLabel;
    QWidget *rightPanel_part1;
    QVBoxLayout *verticalLayout_part1_right;
    QTabWidget *tabWidget;
    QWidget *nfaTab;
    QVBoxLayout *verticalLayout_2;
    QTableWidget *nfaTable;
    QWidget *dfaTab;
    QVBoxLayout *verticalLayout_3;
    QTableWidget *dfaTable;
    QWidget *minDfaTab;
    QVBoxLayout *verticalLayout_4;
    QTableWidget *minDfaTable;
    QWidget *lexerTab;
    QVBoxLayout *verticalLayout_5;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *saveLexerButton;
    QSpacerItem *horizontalSpacer_2;
    QTextEdit *lexerCodeDisplay;
    QWidget *lexFileTab;
    QVBoxLayout *verticalLayout_6;
    QLabel *lexFilePathLabel;
    QTextEdit *lexFileDisplay;
    QWidget *part2Tab;
    QVBoxLayout *verticalLayout_part2_main;
    QTabWidget *part2SubTabs;
    QWidget *grammarAnalysisTab;
    QHBoxLayout *horizontalLayout_part2;
    QSplitter *splitter;
    QWidget *leftPanel;
    QVBoxLayout *verticalLayout_left;
    QLabel *label_grammar;
    QLabel *label_grammar_hint;
    QHBoxLayout *grammarFileOperationLayout;
    QPushButton *openGrammarButton;
    QPushButton *saveGrammarButton;
    QTextEdit *grammarInput;
    QHBoxLayout *grammarOperationLayout;
    QPushButton *calculateFirstFollowButton;
    QPushButton *buildLR0Button;
    QHBoxLayout *grammarOperationLayout2;
    QPushButton *analyzeSLR1Button;
    QPushButton *buildLR1Button;
    QPushButton *clearGrammarButton;
    QLabel *grammarStatusLabel;
    QWidget *rightPanel;
    QVBoxLayout *verticalLayout_right;
    QTabWidget *grammarTabWidget;
    QWidget *firstFollowTab;
    QVBoxLayout *verticalLayout_7;
    QTableWidget *firstFollowTable;
    QWidget *lr0Tab;
    QVBoxLayout *verticalLayout_8;
    QLabel *lr0InfoLabel;
    QTableWidget *lr0Table;
    QWidget *slr1Tab;
    QVBoxLayout *verticalLayout_9;
    QLabel *slr1ResultLabel;
    QTextEdit *slr1DetailText;
    QWidget *lr1DFATab;
    QVBoxLayout *verticalLayout_10;
    QLabel *lr1InfoLabel;
    QTableWidget *lr1Table;
    QWidget *lr1ParseTableTab;
    QVBoxLayout *verticalLayout_11;
    QLabel *lr1ParseTableLabel;
    QTableWidget *lr1ParseTable;
    QWidget *syntaxAnalysisTab;
    QHBoxLayout *horizontalLayout_syntax;
    QSplitter *splitter_syntax;
    QWidget *leftPanel_syntax;
    QVBoxLayout *verticalLayout_left_syntax;
    QLabel *label_source;
    QLabel *label_source_hint;
    QHBoxLayout *sourceFileOperationLayout;
    QPushButton *openSourceButton;
    QPushButton *saveSourceButton;
    QTextEdit *sourceInput;
    QHBoxLayout *parseOperationLayout;
    QPushButton *parseSourceButton;
    QPushButton *clearSourceButton;
    QLabel *parseStatusLabel;
    QWidget *rightPanel_syntax;
    QVBoxLayout *verticalLayout_right_syntax;
    QTabWidget *parseResultTabs;
    QWidget *parseStepsTab;
    QVBoxLayout *verticalLayout_parseSteps;
    QTableWidget *parseStepsTable;
    QWidget *syntaxTreeTab;
    QVBoxLayout *verticalLayout_syntaxTree;
    QTreeWidget *syntaxTreeWidget;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1400, 900);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        mainTabWidget = new QTabWidget(centralwidget);
        mainTabWidget->setObjectName(QString::fromUtf8("mainTabWidget"));
        part1Tab = new QWidget();
        part1Tab->setObjectName(QString::fromUtf8("part1Tab"));
        horizontalLayout_part1 = new QHBoxLayout(part1Tab);
        horizontalLayout_part1->setObjectName(QString::fromUtf8("horizontalLayout_part1"));
        splitter_part1 = new QSplitter(part1Tab);
        splitter_part1->setObjectName(QString::fromUtf8("splitter_part1"));
        splitter_part1->setOrientation(Qt::Horizontal);
        leftPanel_part1 = new QWidget(splitter_part1);
        leftPanel_part1->setObjectName(QString::fromUtf8("leftPanel_part1"));
        verticalLayout_part1_left = new QVBoxLayout(leftPanel_part1);
        verticalLayout_part1_left->setObjectName(QString::fromUtf8("verticalLayout_part1_left"));
        label = new QLabel(leftPanel_part1);
        label->setObjectName(QString::fromUtf8("label"));
        QFont font;
        font.setPointSize(10);
        font.setBold(true);
        font.setWeight(75);
        label->setFont(font);

        verticalLayout_part1_left->addWidget(label);

        fileOperationLayout = new QHBoxLayout();
        fileOperationLayout->setObjectName(QString::fromUtf8("fileOperationLayout"));
        openFileButton = new QPushButton(leftPanel_part1);
        openFileButton->setObjectName(QString::fromUtf8("openFileButton"));

        fileOperationLayout->addWidget(openFileButton);

        saveFileButton = new QPushButton(leftPanel_part1);
        saveFileButton->setObjectName(QString::fromUtf8("saveFileButton"));

        fileOperationLayout->addWidget(saveFileButton);

        fileOperationSpacer = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);

        fileOperationLayout->addItem(fileOperationSpacer);


        verticalLayout_part1_left->addLayout(fileOperationLayout);

        regexInput = new QTextEdit(leftPanel_part1);
        regexInput->setObjectName(QString::fromUtf8("regexInput"));
        QFont font1;
        font1.setFamily(QString::fromUtf8("Consolas"));
        font1.setPointSize(10);
        regexInput->setFont(font1);

        verticalLayout_part1_left->addWidget(regexInput);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        buildNFAButton = new QPushButton(leftPanel_part1);
        buildNFAButton->setObjectName(QString::fromUtf8("buildNFAButton"));

        horizontalLayout->addWidget(buildNFAButton);

        viewLexButton = new QPushButton(leftPanel_part1);
        viewLexButton->setObjectName(QString::fromUtf8("viewLexButton"));

        horizontalLayout->addWidget(viewLexButton);

        clearButton = new QPushButton(leftPanel_part1);
        clearButton->setObjectName(QString::fromUtf8("clearButton"));

        horizontalLayout->addWidget(clearButton);

        horizontalSpacer = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        loadTinyButton = new QPushButton(leftPanel_part1);
        loadTinyButton->setObjectName(QString::fromUtf8("loadTinyButton"));

        horizontalLayout->addWidget(loadTinyButton);


        verticalLayout_part1_left->addLayout(horizontalLayout);

        currentRuleLabel = new QLabel(leftPanel_part1);
        currentRuleLabel->setObjectName(QString::fromUtf8("currentRuleLabel"));
        currentRuleLabel->setFont(font);

        verticalLayout_part1_left->addWidget(currentRuleLabel);

        splitter_part1->addWidget(leftPanel_part1);
        rightPanel_part1 = new QWidget(splitter_part1);
        rightPanel_part1->setObjectName(QString::fromUtf8("rightPanel_part1"));
        verticalLayout_part1_right = new QVBoxLayout(rightPanel_part1);
        verticalLayout_part1_right->setObjectName(QString::fromUtf8("verticalLayout_part1_right"));
        tabWidget = new QTabWidget(rightPanel_part1);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        nfaTab = new QWidget();
        nfaTab->setObjectName(QString::fromUtf8("nfaTab"));
        verticalLayout_2 = new QVBoxLayout(nfaTab);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        nfaTable = new QTableWidget(nfaTab);
        nfaTable->setObjectName(QString::fromUtf8("nfaTable"));
        nfaTable->setAlternatingRowColors(true);

        verticalLayout_2->addWidget(nfaTable);

        tabWidget->addTab(nfaTab, QString());
        dfaTab = new QWidget();
        dfaTab->setObjectName(QString::fromUtf8("dfaTab"));
        verticalLayout_3 = new QVBoxLayout(dfaTab);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        dfaTable = new QTableWidget(dfaTab);
        dfaTable->setObjectName(QString::fromUtf8("dfaTable"));
        dfaTable->setAlternatingRowColors(true);

        verticalLayout_3->addWidget(dfaTable);

        tabWidget->addTab(dfaTab, QString());
        minDfaTab = new QWidget();
        minDfaTab->setObjectName(QString::fromUtf8("minDfaTab"));
        verticalLayout_4 = new QVBoxLayout(minDfaTab);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        minDfaTable = new QTableWidget(minDfaTab);
        minDfaTable->setObjectName(QString::fromUtf8("minDfaTable"));
        minDfaTable->setAlternatingRowColors(true);

        verticalLayout_4->addWidget(minDfaTable);

        tabWidget->addTab(minDfaTab, QString());
        lexerTab = new QWidget();
        lexerTab->setObjectName(QString::fromUtf8("lexerTab"));
        verticalLayout_5 = new QVBoxLayout(lexerTab);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        saveLexerButton = new QPushButton(lexerTab);
        saveLexerButton->setObjectName(QString::fromUtf8("saveLexerButton"));

        horizontalLayout_2->addWidget(saveLexerButton);

        horizontalSpacer_2 = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);


        verticalLayout_5->addLayout(horizontalLayout_2);

        lexerCodeDisplay = new QTextEdit(lexerTab);
        lexerCodeDisplay->setObjectName(QString::fromUtf8("lexerCodeDisplay"));
        QFont font2;
        font2.setFamily(QString::fromUtf8("Consolas"));
        font2.setPointSize(9);
        lexerCodeDisplay->setFont(font2);
        lexerCodeDisplay->setReadOnly(true);

        verticalLayout_5->addWidget(lexerCodeDisplay);

        tabWidget->addTab(lexerTab, QString());
        lexFileTab = new QWidget();
        lexFileTab->setObjectName(QString::fromUtf8("lexFileTab"));
        verticalLayout_6 = new QVBoxLayout(lexFileTab);
        verticalLayout_6->setObjectName(QString::fromUtf8("verticalLayout_6"));
        lexFilePathLabel = new QLabel(lexFileTab);
        lexFilePathLabel->setObjectName(QString::fromUtf8("lexFilePathLabel"));

        verticalLayout_6->addWidget(lexFilePathLabel);

        lexFileDisplay = new QTextEdit(lexFileTab);
        lexFileDisplay->setObjectName(QString::fromUtf8("lexFileDisplay"));
        lexFileDisplay->setFont(font1);
        lexFileDisplay->setReadOnly(true);

        verticalLayout_6->addWidget(lexFileDisplay);

        tabWidget->addTab(lexFileTab, QString());

        verticalLayout_part1_right->addWidget(tabWidget);

        splitter_part1->addWidget(rightPanel_part1);

        horizontalLayout_part1->addWidget(splitter_part1);

        mainTabWidget->addTab(part1Tab, QString());
        part2Tab = new QWidget();
        part2Tab->setObjectName(QString::fromUtf8("part2Tab"));
        verticalLayout_part2_main = new QVBoxLayout(part2Tab);
        verticalLayout_part2_main->setObjectName(QString::fromUtf8("verticalLayout_part2_main"));
        part2SubTabs = new QTabWidget(part2Tab);
        part2SubTabs->setObjectName(QString::fromUtf8("part2SubTabs"));
        grammarAnalysisTab = new QWidget();
        grammarAnalysisTab->setObjectName(QString::fromUtf8("grammarAnalysisTab"));
        horizontalLayout_part2 = new QHBoxLayout(grammarAnalysisTab);
        horizontalLayout_part2->setObjectName(QString::fromUtf8("horizontalLayout_part2"));
        splitter = new QSplitter(grammarAnalysisTab);
        splitter->setObjectName(QString::fromUtf8("splitter"));
        splitter->setOrientation(Qt::Vertical);
        leftPanel = new QWidget(splitter);
        leftPanel->setObjectName(QString::fromUtf8("leftPanel"));
        verticalLayout_left = new QVBoxLayout(leftPanel);
        verticalLayout_left->setObjectName(QString::fromUtf8("verticalLayout_left"));
        label_grammar = new QLabel(leftPanel);
        label_grammar->setObjectName(QString::fromUtf8("label_grammar"));
        label_grammar->setFont(font);

        verticalLayout_left->addWidget(label_grammar);

        label_grammar_hint = new QLabel(leftPanel);
        label_grammar_hint->setObjectName(QString::fromUtf8("label_grammar_hint"));
        QFont font3;
        font3.setPointSize(9);
        label_grammar_hint->setFont(font3);
        label_grammar_hint->setWordWrap(true);

        verticalLayout_left->addWidget(label_grammar_hint);

        grammarFileOperationLayout = new QHBoxLayout();
        grammarFileOperationLayout->setObjectName(QString::fromUtf8("grammarFileOperationLayout"));
        openGrammarButton = new QPushButton(leftPanel);
        openGrammarButton->setObjectName(QString::fromUtf8("openGrammarButton"));

        grammarFileOperationLayout->addWidget(openGrammarButton);

        saveGrammarButton = new QPushButton(leftPanel);
        saveGrammarButton->setObjectName(QString::fromUtf8("saveGrammarButton"));

        grammarFileOperationLayout->addWidget(saveGrammarButton);


        verticalLayout_left->addLayout(grammarFileOperationLayout);

        grammarInput = new QTextEdit(leftPanel);
        grammarInput->setObjectName(QString::fromUtf8("grammarInput"));
        grammarInput->setFont(font1);

        verticalLayout_left->addWidget(grammarInput);

        grammarOperationLayout = new QHBoxLayout();
        grammarOperationLayout->setObjectName(QString::fromUtf8("grammarOperationLayout"));
        calculateFirstFollowButton = new QPushButton(leftPanel);
        calculateFirstFollowButton->setObjectName(QString::fromUtf8("calculateFirstFollowButton"));

        grammarOperationLayout->addWidget(calculateFirstFollowButton);

        buildLR0Button = new QPushButton(leftPanel);
        buildLR0Button->setObjectName(QString::fromUtf8("buildLR0Button"));

        grammarOperationLayout->addWidget(buildLR0Button);


        verticalLayout_left->addLayout(grammarOperationLayout);

        grammarOperationLayout2 = new QHBoxLayout();
        grammarOperationLayout2->setObjectName(QString::fromUtf8("grammarOperationLayout2"));
        analyzeSLR1Button = new QPushButton(leftPanel);
        analyzeSLR1Button->setObjectName(QString::fromUtf8("analyzeSLR1Button"));

        grammarOperationLayout2->addWidget(analyzeSLR1Button);

        buildLR1Button = new QPushButton(leftPanel);
        buildLR1Button->setObjectName(QString::fromUtf8("buildLR1Button"));

        grammarOperationLayout2->addWidget(buildLR1Button);


        verticalLayout_left->addLayout(grammarOperationLayout2);

        clearGrammarButton = new QPushButton(leftPanel);
        clearGrammarButton->setObjectName(QString::fromUtf8("clearGrammarButton"));

        verticalLayout_left->addWidget(clearGrammarButton);

        grammarStatusLabel = new QLabel(leftPanel);
        grammarStatusLabel->setObjectName(QString::fromUtf8("grammarStatusLabel"));
        QFont font4;
        font4.setPointSize(9);
        font4.setBold(true);
        font4.setWeight(75);
        grammarStatusLabel->setFont(font4);
        grammarStatusLabel->setWordWrap(true);

        verticalLayout_left->addWidget(grammarStatusLabel);

        splitter->addWidget(leftPanel);
        rightPanel = new QWidget(splitter);
        rightPanel->setObjectName(QString::fromUtf8("rightPanel"));
        verticalLayout_right = new QVBoxLayout(rightPanel);
        verticalLayout_right->setObjectName(QString::fromUtf8("verticalLayout_right"));
        grammarTabWidget = new QTabWidget(rightPanel);
        grammarTabWidget->setObjectName(QString::fromUtf8("grammarTabWidget"));
        firstFollowTab = new QWidget();
        firstFollowTab->setObjectName(QString::fromUtf8("firstFollowTab"));
        verticalLayout_7 = new QVBoxLayout(firstFollowTab);
        verticalLayout_7->setObjectName(QString::fromUtf8("verticalLayout_7"));
        firstFollowTable = new QTableWidget(firstFollowTab);
        if (firstFollowTable->columnCount() < 3)
            firstFollowTable->setColumnCount(3);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        firstFollowTable->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        firstFollowTable->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        firstFollowTable->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        firstFollowTable->setObjectName(QString::fromUtf8("firstFollowTable"));
        firstFollowTable->setAlternatingRowColors(true);
        firstFollowTable->setColumnCount(3);

        verticalLayout_7->addWidget(firstFollowTable);

        grammarTabWidget->addTab(firstFollowTab, QString());
        lr0Tab = new QWidget();
        lr0Tab->setObjectName(QString::fromUtf8("lr0Tab"));
        verticalLayout_8 = new QVBoxLayout(lr0Tab);
        verticalLayout_8->setObjectName(QString::fromUtf8("verticalLayout_8"));
        lr0InfoLabel = new QLabel(lr0Tab);
        lr0InfoLabel->setObjectName(QString::fromUtf8("lr0InfoLabel"));
        lr0InfoLabel->setFont(font4);

        verticalLayout_8->addWidget(lr0InfoLabel);

        lr0Table = new QTableWidget(lr0Tab);
        lr0Table->setObjectName(QString::fromUtf8("lr0Table"));
        lr0Table->setAlternatingRowColors(true);

        verticalLayout_8->addWidget(lr0Table);

        grammarTabWidget->addTab(lr0Tab, QString());
        slr1Tab = new QWidget();
        slr1Tab->setObjectName(QString::fromUtf8("slr1Tab"));
        verticalLayout_9 = new QVBoxLayout(slr1Tab);
        verticalLayout_9->setObjectName(QString::fromUtf8("verticalLayout_9"));
        slr1ResultLabel = new QLabel(slr1Tab);
        slr1ResultLabel->setObjectName(QString::fromUtf8("slr1ResultLabel"));
        QFont font5;
        font5.setPointSize(14);
        font5.setBold(true);
        font5.setWeight(75);
        slr1ResultLabel->setFont(font5);
        slr1ResultLabel->setAlignment(Qt::AlignCenter);

        verticalLayout_9->addWidget(slr1ResultLabel);

        slr1DetailText = new QTextEdit(slr1Tab);
        slr1DetailText->setObjectName(QString::fromUtf8("slr1DetailText"));
        slr1DetailText->setFont(font1);
        slr1DetailText->setReadOnly(true);

        verticalLayout_9->addWidget(slr1DetailText);

        grammarTabWidget->addTab(slr1Tab, QString());
        lr1DFATab = new QWidget();
        lr1DFATab->setObjectName(QString::fromUtf8("lr1DFATab"));
        verticalLayout_10 = new QVBoxLayout(lr1DFATab);
        verticalLayout_10->setObjectName(QString::fromUtf8("verticalLayout_10"));
        lr1InfoLabel = new QLabel(lr1DFATab);
        lr1InfoLabel->setObjectName(QString::fromUtf8("lr1InfoLabel"));
        lr1InfoLabel->setFont(font4);

        verticalLayout_10->addWidget(lr1InfoLabel);

        lr1Table = new QTableWidget(lr1DFATab);
        lr1Table->setObjectName(QString::fromUtf8("lr1Table"));
        lr1Table->setAlternatingRowColors(true);

        verticalLayout_10->addWidget(lr1Table);

        grammarTabWidget->addTab(lr1DFATab, QString());
        lr1ParseTableTab = new QWidget();
        lr1ParseTableTab->setObjectName(QString::fromUtf8("lr1ParseTableTab"));
        verticalLayout_11 = new QVBoxLayout(lr1ParseTableTab);
        verticalLayout_11->setObjectName(QString::fromUtf8("verticalLayout_11"));
        lr1ParseTableLabel = new QLabel(lr1ParseTableTab);
        lr1ParseTableLabel->setObjectName(QString::fromUtf8("lr1ParseTableLabel"));
        lr1ParseTableLabel->setFont(font);
        lr1ParseTableLabel->setAlignment(Qt::AlignCenter);

        verticalLayout_11->addWidget(lr1ParseTableLabel);

        lr1ParseTable = new QTableWidget(lr1ParseTableTab);
        lr1ParseTable->setObjectName(QString::fromUtf8("lr1ParseTable"));
        lr1ParseTable->setAlternatingRowColors(true);

        verticalLayout_11->addWidget(lr1ParseTable);

        grammarTabWidget->addTab(lr1ParseTableTab, QString());

        verticalLayout_right->addWidget(grammarTabWidget);

        splitter->addWidget(rightPanel);

        horizontalLayout_part2->addWidget(splitter);

        part2SubTabs->addTab(grammarAnalysisTab, QString());
        syntaxAnalysisTab = new QWidget();
        syntaxAnalysisTab->setObjectName(QString::fromUtf8("syntaxAnalysisTab"));
        horizontalLayout_syntax = new QHBoxLayout(syntaxAnalysisTab);
        horizontalLayout_syntax->setObjectName(QString::fromUtf8("horizontalLayout_syntax"));
        splitter_syntax = new QSplitter(syntaxAnalysisTab);
        splitter_syntax->setObjectName(QString::fromUtf8("splitter_syntax"));
        splitter_syntax->setOrientation(Qt::Vertical);
        leftPanel_syntax = new QWidget(splitter_syntax);
        leftPanel_syntax->setObjectName(QString::fromUtf8("leftPanel_syntax"));
        verticalLayout_left_syntax = new QVBoxLayout(leftPanel_syntax);
        verticalLayout_left_syntax->setObjectName(QString::fromUtf8("verticalLayout_left_syntax"));
        label_source = new QLabel(leftPanel_syntax);
        label_source->setObjectName(QString::fromUtf8("label_source"));
        label_source->setFont(font);

        verticalLayout_left_syntax->addWidget(label_source);

        label_source_hint = new QLabel(leftPanel_syntax);
        label_source_hint->setObjectName(QString::fromUtf8("label_source_hint"));
        label_source_hint->setFont(font3);
        label_source_hint->setWordWrap(true);

        verticalLayout_left_syntax->addWidget(label_source_hint);

        sourceFileOperationLayout = new QHBoxLayout();
        sourceFileOperationLayout->setObjectName(QString::fromUtf8("sourceFileOperationLayout"));
        openSourceButton = new QPushButton(leftPanel_syntax);
        openSourceButton->setObjectName(QString::fromUtf8("openSourceButton"));

        sourceFileOperationLayout->addWidget(openSourceButton);

        saveSourceButton = new QPushButton(leftPanel_syntax);
        saveSourceButton->setObjectName(QString::fromUtf8("saveSourceButton"));

        sourceFileOperationLayout->addWidget(saveSourceButton);


        verticalLayout_left_syntax->addLayout(sourceFileOperationLayout);

        sourceInput = new QTextEdit(leftPanel_syntax);
        sourceInput->setObjectName(QString::fromUtf8("sourceInput"));
        sourceInput->setFont(font1);

        verticalLayout_left_syntax->addWidget(sourceInput);

        parseOperationLayout = new QHBoxLayout();
        parseOperationLayout->setObjectName(QString::fromUtf8("parseOperationLayout"));
        parseSourceButton = new QPushButton(leftPanel_syntax);
        parseSourceButton->setObjectName(QString::fromUtf8("parseSourceButton"));

        parseOperationLayout->addWidget(parseSourceButton);

        clearSourceButton = new QPushButton(leftPanel_syntax);
        clearSourceButton->setObjectName(QString::fromUtf8("clearSourceButton"));

        parseOperationLayout->addWidget(clearSourceButton);


        verticalLayout_left_syntax->addLayout(parseOperationLayout);

        parseStatusLabel = new QLabel(leftPanel_syntax);
        parseStatusLabel->setObjectName(QString::fromUtf8("parseStatusLabel"));
        parseStatusLabel->setFont(font4);
        parseStatusLabel->setWordWrap(true);

        verticalLayout_left_syntax->addWidget(parseStatusLabel);

        splitter_syntax->addWidget(leftPanel_syntax);
        rightPanel_syntax = new QWidget(splitter_syntax);
        rightPanel_syntax->setObjectName(QString::fromUtf8("rightPanel_syntax"));
        verticalLayout_right_syntax = new QVBoxLayout(rightPanel_syntax);
        verticalLayout_right_syntax->setObjectName(QString::fromUtf8("verticalLayout_right_syntax"));
        parseResultTabs = new QTabWidget(rightPanel_syntax);
        parseResultTabs->setObjectName(QString::fromUtf8("parseResultTabs"));
        parseStepsTab = new QWidget();
        parseStepsTab->setObjectName(QString::fromUtf8("parseStepsTab"));
        verticalLayout_parseSteps = new QVBoxLayout(parseStepsTab);
        verticalLayout_parseSteps->setObjectName(QString::fromUtf8("verticalLayout_parseSteps"));
        parseStepsTable = new QTableWidget(parseStepsTab);
        parseStepsTable->setObjectName(QString::fromUtf8("parseStepsTable"));
        parseStepsTable->setAlternatingRowColors(true);

        verticalLayout_parseSteps->addWidget(parseStepsTable);

        parseResultTabs->addTab(parseStepsTab, QString());
        syntaxTreeTab = new QWidget();
        syntaxTreeTab->setObjectName(QString::fromUtf8("syntaxTreeTab"));
        verticalLayout_syntaxTree = new QVBoxLayout(syntaxTreeTab);
        verticalLayout_syntaxTree->setObjectName(QString::fromUtf8("verticalLayout_syntaxTree"));
        syntaxTreeWidget = new QTreeWidget(syntaxTreeTab);
        syntaxTreeWidget->setObjectName(QString::fromUtf8("syntaxTreeWidget"));
        syntaxTreeWidget->setAlternatingRowColors(true);
        syntaxTreeWidget->setAnimated(true);
        syntaxTreeWidget->setHeaderHidden(false);

        verticalLayout_syntaxTree->addWidget(syntaxTreeWidget);

        parseResultTabs->addTab(syntaxTreeTab, QString());

        verticalLayout_right_syntax->addWidget(parseResultTabs);

        splitter_syntax->addWidget(rightPanel_syntax);

        horizontalLayout_syntax->addWidget(splitter_syntax);

        part2SubTabs->addTab(syntaxAnalysisTab, QString());

        verticalLayout_part2_main->addWidget(part2SubTabs);

        mainTabWidget->addTab(part2Tab, QString());

        verticalLayout->addWidget(mainTabWidget);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 1400, 21));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        mainTabWidget->setCurrentIndex(0);
        tabWidget->setCurrentIndex(0);
        part2SubTabs->setCurrentIndex(1);
        grammarTabWidget->setCurrentIndex(0);
        parseResultTabs->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\347\274\226\350\257\221\345\216\237\347\220\206\345\256\236\351\252\214\347\263\273\347\273\237", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "\350\276\223\345\205\245\350\257\215\346\263\225\350\247\204\345\210\231", nullptr));
        openFileButton->setText(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200\346\226\207\344\273\266", nullptr));
        saveFileButton->setText(QCoreApplication::translate("MainWindow", "\344\277\235\345\255\230\346\226\207\344\273\266", nullptr));
        regexInput->setPlaceholderText(QCoreApplication::translate("MainWindow", "\344\276\213\345\246\202:\n"
"IF100 = (i|I)(f|F)\n"
"ID200 = [a-zA-Z_][a-zA-Z0-9_]*\n"
"NUM201 = [0-9]+\n"
"OP300 = \\+ | - | \\* | /", nullptr));
        buildNFAButton->setText(QCoreApplication::translate("MainWindow", "\346\236\204\345\273\272\350\207\252\345\212\250\346\234\272\357\274\210NFA\342\206\222DFA\342\206\222\346\234\200\345\260\217\345\214\226\357\274\211", nullptr));
        viewLexButton->setText(QCoreApplication::translate("MainWindow", "\351\242\204\350\247\210 Lex \346\226\207\344\273\266", nullptr));
        clearButton->setText(QCoreApplication::translate("MainWindow", "\346\270\205\347\251\272", nullptr));
        loadTinyButton->setText(QCoreApplication::translate("MainWindow", "\345\212\240\350\275\275\347\244\272\344\276\213\357\274\232TINY \350\257\215\346\263\225\350\247\204\345\210\231", nullptr));
        currentRuleLabel->setText(QString());
        tabWidget->setTabText(tabWidget->indexOf(nfaTab), QCoreApplication::translate("MainWindow", "NFA\347\212\266\346\200\201\350\275\254\346\215\242\350\241\250", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(dfaTab), QCoreApplication::translate("MainWindow", "DFA\347\212\266\346\200\201\350\275\254\346\215\242\350\241\250", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(minDfaTab), QCoreApplication::translate("MainWindow", "\346\234\200\345\260\217\345\214\226DFA\347\212\266\346\200\201\350\275\254\346\215\242\350\241\250", nullptr));
        saveLexerButton->setText(QCoreApplication::translate("MainWindow", "\344\277\235\345\255\230\344\270\272 lexer.cpp", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(lexerTab), QCoreApplication::translate("MainWindow", "\347\224\237\346\210\220\347\232\204\350\257\215\346\263\225\345\210\206\346\236\220\345\231\250\344\273\243\347\240\201", nullptr));
        lexFilePathLabel->setText(QCoreApplication::translate("MainWindow", "\345\275\223\345\211\215 Lex \346\226\207\344\273\266\357\274\232\346\234\252\345\212\240\350\275\275", nullptr));
        lexFileDisplay->setPlaceholderText(QCoreApplication::translate("MainWindow", "\347\202\271\345\207\273\342\200\234\351\242\204\350\247\210 Lex \346\226\207\344\273\266\342\200\235\346\214\211\351\222\256\345\212\240\350\275\275 .lex \346\226\207\344\273\266", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(lexFileTab), QCoreApplication::translate("MainWindow", "Lex \346\226\207\344\273\266\345\206\205\345\256\271", nullptr));
        mainTabWidget->setTabText(mainTabWidget->indexOf(part1Tab), QCoreApplication::translate("MainWindow", "reg2lex", nullptr));
        label_grammar->setText(QCoreApplication::translate("MainWindow", "\350\276\223\345\205\245BNF\346\226\207\346\263\225", nullptr));
        label_grammar_hint->setText(QCoreApplication::translate("MainWindow", "\346\240\274\345\274\217\357\274\232\351\235\236\347\273\210\347\273\223\347\254\246 -> \344\272\247\347\224\237\345\274\217\357\274\233# \350\241\250\347\244\272\347\251\272\344\270\262\357\274\214| \345\210\206\351\232\224\345\200\231\351\200\211\345\274\217", nullptr));
        openGrammarButton->setText(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200\346\226\207\346\263\225\346\226\207\344\273\266", nullptr));
        saveGrammarButton->setText(QCoreApplication::translate("MainWindow", "\344\277\235\345\255\230\346\226\207\346\263\225\346\226\207\344\273\266", nullptr));
        grammarInput->setPlaceholderText(QCoreApplication::translate("MainWindow", "\344\276\213\345\246\202:\n"
"E -> E + T | T\n"
"T -> T * F | F\n"
"F -> ( E ) | id\n"
"\n"
"\346\210\226\357\274\232\n"
"S -> A B\n"
"A -> a | #\n"
"B -> b", nullptr));
        calculateFirstFollowButton->setText(QCoreApplication::translate("MainWindow", "   \345\210\244\346\226\255First/Follow\351\233\206\345\220\210", nullptr));
        buildLR0Button->setText(QCoreApplication::translate("MainWindow", "\346\236\204\345\273\272LR(0)\350\207\252\345\212\250\346\234\272", nullptr));
        analyzeSLR1Button->setText(QCoreApplication::translate("MainWindow", "\345\210\244\346\226\255SLR(1)\346\226\207\346\263\225", nullptr));
        buildLR1Button->setText(QCoreApplication::translate("MainWindow", "\346\236\204\345\273\272LR(1)\350\207\252\345\212\250\346\234\272", nullptr));
        clearGrammarButton->setText(QCoreApplication::translate("MainWindow", "\346\270\205\347\251\272", nullptr));
        grammarStatusLabel->setText(QString());
        QTableWidgetItem *___qtablewidgetitem = firstFollowTable->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("MainWindow", "\351\235\236\347\273\210\347\273\223\347\254\246", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = firstFollowTable->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("MainWindow", "First\351\233\206\345\220\210", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = firstFollowTable->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("MainWindow", "Follow\351\233\206\345\220\210", nullptr));
        grammarTabWidget->setTabText(grammarTabWidget->indexOf(firstFollowTab), QCoreApplication::translate("MainWindow", "First/Follow \351\233\206\345\220\210", nullptr));
        lr0InfoLabel->setText(QCoreApplication::translate("MainWindow", "LR(0)\350\207\252\345\212\250\346\234\272\344\277\241\346\201\257: \346\234\252\346\236\204\345\273\272", nullptr));
        grammarTabWidget->setTabText(grammarTabWidget->indexOf(lr0Tab), QCoreApplication::translate("MainWindow", "LR(0)\350\207\252\345\212\250\346\234\272", nullptr));
        slr1ResultLabel->setText(QString());
        grammarTabWidget->setTabText(grammarTabWidget->indexOf(slr1Tab), QCoreApplication::translate("MainWindow", "SLR(1)\345\210\206\346\236\220", nullptr));
        lr1InfoLabel->setText(QCoreApplication::translate("MainWindow", "LR(1)\350\207\252\345\212\250\346\234\272\344\277\241\346\201\257: \346\234\252\346\236\204\345\273\272", nullptr));
        grammarTabWidget->setTabText(grammarTabWidget->indexOf(lr1DFATab), QCoreApplication::translate("MainWindow", "LR(1)\350\207\252\345\212\250\346\234\272", nullptr));
        lr1ParseTableLabel->setText(QCoreApplication::translate("MainWindow", "ACTION/GOTO \350\241\250", nullptr));
        grammarTabWidget->setTabText(grammarTabWidget->indexOf(lr1ParseTableTab), QCoreApplication::translate("MainWindow", "LR(1)\345\210\206\346\236\220\350\241\250", nullptr));
        part2SubTabs->setTabText(part2SubTabs->indexOf(grammarAnalysisTab), QCoreApplication::translate("MainWindow", "BNF\346\226\207\346\263\225\345\210\206\346\236\220", nullptr));
        label_source->setText(QCoreApplication::translate("MainWindow", "\350\276\223\345\205\245\346\272\220\347\250\213\345\272\217\347\232\204\350\257\215\346\263\225\350\276\223\345\207\272\357\274\210.lex\357\274\211", nullptr));
        label_source_hint->setText(QString());
        openSourceButton->setText(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200\346\226\207\344\273\266", nullptr));
        saveSourceButton->setText(QCoreApplication::translate("MainWindow", "\344\277\235\345\255\230\346\226\207\344\273\266", nullptr));
        sourceInput->setPlaceholderText(QCoreApplication::translate("MainWindow", "\344\276\213\345\246\202:\n"
"read 106\n"
"id 200\n"
"; 313\n"
"if 100", nullptr));
        parseSourceButton->setText(QCoreApplication::translate("MainWindow", "\350\257\255\346\263\225\345\210\206\346\236\220", nullptr));
        clearSourceButton->setText(QCoreApplication::translate("MainWindow", "\346\270\205\347\251\272", nullptr));
        parseStatusLabel->setText(QCoreApplication::translate("MainWindow", "\346\217\220\347\244\272\357\274\232\350\257\267\345\205\210\345\234\250\342\200\234BNF \346\226\207\346\263\225\345\210\206\346\236\220\342\200\235\344\270\255\346\236\204\345\273\272 LR(1) \350\207\252\345\212\250\346\234\272", nullptr));
        parseResultTabs->setTabText(parseResultTabs->indexOf(parseStepsTab), QCoreApplication::translate("MainWindow", "\350\257\255\346\263\225\345\210\206\346\236\220\350\277\207\347\250\213", nullptr));
        QTreeWidgetItem *___qtreewidgetitem = syntaxTreeWidget->headerItem();
        ___qtreewidgetitem->setText(0, QCoreApplication::translate("MainWindow", "\350\257\255\346\263\225\346\240\221", nullptr));
        parseResultTabs->setTabText(parseResultTabs->indexOf(syntaxTreeTab), QCoreApplication::translate("MainWindow", "\350\257\255\346\263\225\346\240\221\347\224\237\346\210\220", nullptr));
        part2SubTabs->setTabText(part2SubTabs->indexOf(syntaxAnalysisTab), QCoreApplication::translate("MainWindow", "\350\257\255\346\263\225\345\210\206\346\236\220", nullptr));
        mainTabWidget->setTabText(mainTabWidget->indexOf(part2Tab), QCoreApplication::translate("MainWindow", "phraser", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
