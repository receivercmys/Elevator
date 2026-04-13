#include "frontend/MainWindow.h"

#include "frontend/ElevatorDoorWidget.h"

#include <QAbstractSpinBox>
#include <QFormLayout>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLayout>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QSpinBox>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QWidget>
#include <algorithm>

namespace elevator {
namespace {

constexpr int kDoorAnimationDurationMs = 480;

void clearLayout(QLayout* layout) {
    if (!layout) {
        return;
    }

    while (QLayoutItem* item = layout->takeAt(0)) {
        if (QLayout* childLayout = item->layout()) {
            clearLayout(childLayout);
            delete childLayout;
        }
        if (QWidget* widget = item->widget()) {
            delete widget;
        }
        delete item;
    }
}

QString hintBoxStyle(bool isError) {
    if (isError) {
        return QStringLiteral(
            "background: rgba(92, 29, 29, 0.84);"
            "border: 1px solid rgba(212, 109, 109, 0.75);"
            "border-radius: 16px;"
            "padding: 12px 14px;"
            "color: #ffd5d5;"
            "font-size: 13px;"
            "font-weight: 700;");
    }

    return QStringLiteral(
        "background: rgba(24, 47, 59, 0.86);"
        "border: 1px solid rgba(88, 156, 181, 0.65);"
        "border-radius: 16px;"
        "padding: 12px 14px;"
        "color: #d5f6ff;"
        "font-size: 13px;"
        "font-weight: 700;");
}

QString statusBoxStyle(bool isError) {
    if (isError) {
        return QStringLiteral(
            "background: rgba(70, 23, 23, 0.88);"
            "border: 1px solid rgba(208, 115, 115, 0.58);"
            "border-radius: 14px;"
            "padding: 10px 14px;"
            "color: #ffdada;"
            "font-size: 13px;"
            "font-weight: 700;");
    }

    return QStringLiteral(
        "background: rgba(18, 32, 40, 0.92);"
        "border: 1px solid rgba(90, 147, 171, 0.35);"
        "border-radius: 14px;"
        "padding: 10px 14px;"
        "color: #d8eef6;"
        "font-size: 13px;"
        "font-weight: 700;");
}

QString selectionChipStyle(int mode) {
    switch (mode) {
        case 1:
            return QStringLiteral(
                "background: rgba(95, 68, 20, 0.86);"
                "border: 1px solid rgba(255, 198, 97, 0.60);"
                "border-radius: 999px;"
                "padding: 9px 16px;"
                "color: #ffe1a8;"
                "font-size: 12px;"
                "font-weight: 800;"
                "letter-spacing: 1px;");
        case 2:
            return QStringLiteral(
                "background: rgba(26, 68, 72, 0.88);"
                "border: 1px solid rgba(114, 235, 214, 0.56);"
                "border-radius: 999px;"
                "padding: 9px 16px;"
                "color: #bbfff2;"
                "font-size: 12px;"
                "font-weight: 800;"
                "letter-spacing: 1px;");
        default:
            return QStringLiteral(
                "background: rgba(42, 49, 58, 0.88);"
                "border: 1px solid rgba(123, 138, 153, 0.40);"
                "border-radius: 999px;"
                "padding: 9px 16px;"
                "color: #c7d1db;"
                "font-size: 12px;"
                "font-weight: 800;"
                "letter-spacing: 1px;");
    }
}

QString floorButtonStyle(bool isCurrent, bool isSelected, bool enabled) {
    QString borderColor = QStringLiteral("#6a7683");
    QString textColor = QStringLiteral("#dfe6ee");
    QString background = QStringLiteral(
        "qradialgradient(cx:0.35, cy:0.30, radius:1.0, fx:0.35, fy:0.30, stop:0 #596574, stop:0.45 #3b4552, stop:1 #212731)");
    QString hoverBackground = QStringLiteral(
        "qradialgradient(cx:0.35, cy:0.30, radius:1.0, fx:0.35, fy:0.30, stop:0 #677282, stop:0.45 #444f5d, stop:1 #252c37)");

    if (isCurrent && isSelected) {
        borderColor = QStringLiteral("#7de6d5");
        textColor = QStringLiteral("#d8fffb");
        background = QStringLiteral(
            "qradialgradient(cx:0.35, cy:0.30, radius:1.0, fx:0.35, fy:0.30, stop:0 #58b8b7, stop:0.50 #2d7b80, stop:1 #173840)");
        hoverBackground = QStringLiteral(
            "qradialgradient(cx:0.35, cy:0.30, radius:1.0, fx:0.35, fy:0.30, stop:0 #6ccfd0, stop:0.50 #358a91, stop:1 #1b424b)");
    } else if (isCurrent) {
        borderColor = QStringLiteral("#86d59d");
        textColor = QStringLiteral("#dcffe6");
        background = QStringLiteral(
            "qradialgradient(cx:0.35, cy:0.30, radius:1.0, fx:0.35, fy:0.30, stop:0 #5ea76f, stop:0.50 #2d6e43, stop:1 #183925)");
        hoverBackground = QStringLiteral(
            "qradialgradient(cx:0.35, cy:0.30, radius:1.0, fx:0.35, fy:0.30, stop:0 #72bb81, stop:0.50 #367d4d, stop:1 #1a412a)");
    } else if (isSelected) {
        borderColor = QStringLiteral("#ffcb72");
        textColor = QStringLiteral("#ffe4b5");
        background = QStringLiteral(
            "qradialgradient(cx:0.35, cy:0.30, radius:1.0, fx:0.35, fy:0.30, stop:0 #d39a3c, stop:0.50 #8f5f18, stop:1 #43290e)");
        hoverBackground = QStringLiteral(
            "qradialgradient(cx:0.35, cy:0.30, radius:1.0, fx:0.35, fy:0.30, stop:0 #e4aa44, stop:0.50 #9d681d, stop:1 #4a2d10)");
    }

    const QString disabledText = enabled ? textColor : QStringLiteral("#7e8a98");
    const QString disabledBorder = enabled ? borderColor : QStringLiteral("#4d5662");
    const QString disabledBackground = enabled
                                           ? background
                                           : QStringLiteral(
                                                 "qradialgradient(cx:0.35, cy:0.30, radius:1.0, fx:0.35, fy:0.30, stop:0 #46505d, stop:0.50 #2d3540, stop:1 #1d232c)");

    return QStringLiteral(
               "QPushButton {"
               "  border: 2px solid %1;"
               "  border-radius: 36px;"
               "  padding: 0;"
               "  color: %2;"
               "  background: %3;"
               "  font-family: 'Bahnschrift SemiBold';"
               "  font-size: 24px;"
               "  font-weight: 800;"
               "}"
               "QPushButton:hover {"
               "  background: %4;"
               "}"
               "QPushButton:pressed {"
               "  padding-top: 1px;"
               "}"
               "QPushButton:disabled {"
               "  color: %5;"
               "  border: 2px solid %6;"
               "  background: %7;"
               "}")
        .arg(borderColor, textColor, background, hoverBackground, disabledText, disabledBorder, disabledBackground);
}

QString floorButtonCaption(bool isCurrent, bool isSelected, bool moving) {
    if (isCurrent && isSelected) {
        return moving ? QStringLiteral("当前 / 目标") : QStringLiteral("当前楼层");
    }
    if (isCurrent) {
        return moving ? QStringLiteral("当前所在") : QStringLiteral("当前楼层");
    }
    if (isSelected) {
        return QStringLiteral("目标楼层");
    }
    return QStringLiteral(" ");
}

QString floorButtonCaptionStyle(bool isCurrent, bool isSelected) {
    QString color = QStringLiteral("#7f8a97");
    if (isCurrent && isSelected) {
        color = QStringLiteral("#9cf2e5");
    } else if (isCurrent) {
        color = QStringLiteral("#a4efb7");
    } else if (isSelected) {
        color = QStringLiteral("#ffd485");
    }

    return QStringLiteral(
        "color: %1;"
        "font-family: 'Microsoft YaHei UI';"
        "font-size: 11px;"
        "font-weight: 700;")
        .arg(color);
}

}  // namespace

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    buildUi();

    timer_.setInterval(560);
    dispatchTimer_.setSingleShot(true);

    connect(&timer_, &QTimer::timeout, this, &MainWindow::advanceSimulation);
    connect(&dispatchTimer_, &QTimer::timeout, this, &MainWindow::finalizePendingRequest);
    connect(initButton_, &QPushButton::clicked, this, &MainWindow::handleInitialize);
    connect(upButton_, &QPushButton::clicked, this, &MainWindow::handleUpRequest);
    connect(downButton_, &QPushButton::clicked, this, &MainWindow::handleDownRequest);
    connect(resetButton_, &QPushButton::clicked, this, &MainWindow::handleReset);
    connect(minFloorSpin_, qOverload<int>(&QSpinBox::valueChanged), this, &MainWindow::syncSpinRanges);
    connect(maxFloorSpin_, qOverload<int>(&QSpinBox::valueChanged), this, &MainWindow::syncSpinRanges);

    syncSpinRanges();
    setInitHint(QStringLiteral("请输入楼层范围和起始楼层。"));
    setStatus(QStringLiteral("请先完成初始化。"));
    syncDoorWidget(true);
    pages_->setCurrentWidget(initPage_);
    refreshUi();
}

void MainWindow::buildUi() {
    setWindowTitle(QStringLiteral("电梯控制台"));
    resize(1280, 820);
    setMinimumSize(1080, 720);

    auto* central = new QWidget(this);
    central->setObjectName(QStringLiteral("deckSurface"));
    setCentralWidget(central);

    auto* rootLayout = new QVBoxLayout(central);
    rootLayout->setContentsMargins(22, 22, 22, 22);
    rootLayout->setSpacing(0);

    pages_ = new QStackedWidget(central);
    rootLayout->addWidget(pages_);

    initPage_ = new QWidget(pages_);
    pages_->addWidget(initPage_);

    auto* initPageLayout = new QHBoxLayout(initPage_);
    initPageLayout->setContentsMargins(0, 0, 0, 0);
    initPageLayout->addStretch();

    auto* initCard = new QFrame(initPage_);
    initCard->setObjectName(QStringLiteral("initCard"));
    initCard->setMaximumWidth(540);
    auto* initCardLayout = new QVBoxLayout(initCard);
    initCardLayout->setContentsMargins(36, 36, 36, 36);
    initCardLayout->setSpacing(20);

    auto* initTitle = new QLabel(QStringLiteral("初始化电梯"), initCard);
    initTitle->setObjectName(QStringLiteral("initTitle"));

    auto* initSubTitle = new QLabel(QStringLiteral("设定井道范围和轿厢初始层位，然后进入控制页面。"), initCard);
    initSubTitle->setObjectName(QStringLiteral("shaftNote"));
    initSubTitle->setWordWrap(true);

    minFloorSpin_ = new QSpinBox(initCard);
    maxFloorSpin_ = new QSpinBox(initCard);
    startFloorSpin_ = new QSpinBox(initCard);
    for (QSpinBox* spinBox : {minFloorSpin_, maxFloorSpin_, startFloorSpin_}) {
        spinBox->setRange(-20, 99);
        spinBox->setButtonSymbols(QAbstractSpinBox::NoButtons);
        spinBox->setMinimumHeight(56);
    }
    minFloorSpin_->setValue(1);
    maxFloorSpin_->setValue(10);
    startFloorSpin_->setValue(1);

    auto* initForm = new QFormLayout();
    initForm->setContentsMargins(0, 8, 0, 0);
    initForm->setHorizontalSpacing(18);
    initForm->setVerticalSpacing(16);
    initForm->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);

    auto* minFloorLabel = new QLabel(QStringLiteral("最低楼层"), initCard);
    auto* maxFloorLabel = new QLabel(QStringLiteral("最高楼层"), initCard);
    auto* startFloorLabel = new QLabel(QStringLiteral("初始楼层"), initCard);
    for (QLabel* label : {minFloorLabel, maxFloorLabel, startFloorLabel}) {
        label->setObjectName(QStringLiteral("initFormLabel"));
    }

    initForm->addRow(minFloorLabel, minFloorSpin_);
    initForm->addRow(maxFloorLabel, maxFloorSpin_);
    initForm->addRow(startFloorLabel, startFloorSpin_);

    initButton_ = new QPushButton(QStringLiteral("进入操纵盘"), initCard);
    initButton_->setObjectName(QStringLiteral("launchButton"));
    initButton_->setMinimumHeight(58);

    initHintLabel_ = new QLabel(initCard);
    initHintLabel_->setObjectName(QStringLiteral("infoLabel"));
    initHintLabel_->setWordWrap(true);

    initCardLayout->addWidget(initTitle);
    initCardLayout->addWidget(initSubTitle);
    initCardLayout->addLayout(initForm);
    initCardLayout->addWidget(initButton_);
    initCardLayout->addWidget(initHintLabel_);
    initCardLayout->addStretch();

    initPageLayout->addWidget(initCard, 0, Qt::AlignVCenter);
    initPageLayout->addStretch();

    controlPage_ = new QWidget(pages_);
    pages_->addWidget(controlPage_);

    auto* controlLayout = new QHBoxLayout(controlPage_);
    controlLayout->setContentsMargins(0, 0, 0, 0);
    controlLayout->setSpacing(24);

    auto* sceneShell = new QFrame(controlPage_);
    sceneShell->setObjectName(QStringLiteral("sceneShell"));
    auto* sceneLayout = new QVBoxLayout(sceneShell);
    sceneLayout->setContentsMargins(26, 26, 26, 26);
    sceneLayout->setSpacing(16);

    auto* sceneHeaderRow = new QHBoxLayout();
    sceneHeaderRow->setContentsMargins(0, 0, 0, 0);
    sceneHeaderRow->setSpacing(16);

    auto* sceneTextColumn = new QVBoxLayout();
    sceneTextColumn->setContentsMargins(0, 0, 0, 0);
    sceneTextColumn->setSpacing(8);

    auto* sceneTitle = new QLabel(QStringLiteral("电梯"), sceneShell);
    sceneTitle->setObjectName(QStringLiteral("shaftTitle"));

    auto* sceneNote = new QLabel(QStringLiteral("保持门体为主视觉，发车前关门，到站后开门。"), sceneShell);
    sceneNote->setObjectName(QStringLiteral("shaftNote"));
    sceneNote->setWordWrap(true);

    sceneTextColumn->addWidget(sceneTitle);
    sceneTextColumn->addWidget(sceneNote);
    sceneTextColumn->addStretch();

    auto* currentFloorCard = new QFrame(sceneShell);
    currentFloorCard->setObjectName(QStringLiteral("currentFloorCard"));
    currentFloorCard->setFixedWidth(112);

    auto* currentFloorCardLayout = new QVBoxLayout(currentFloorCard);
    currentFloorCardLayout->setContentsMargins(14, 12, 14, 12);
    currentFloorCardLayout->setSpacing(4);

    auto* currentFloorCardTitle = new QLabel(QStringLiteral("当前楼层"), currentFloorCard);
    currentFloorCardTitle->setObjectName(QStringLiteral("currentFloorCardTitle"));
    currentFloorCardTitle->setAlignment(Qt::AlignCenter);

    currentFloorCardValueLabel_ = new QLabel(QStringLiteral("--"), currentFloorCard);
    currentFloorCardValueLabel_->setObjectName(QStringLiteral("currentFloorCardValue"));
    currentFloorCardValueLabel_->setAlignment(Qt::AlignCenter);

    currentFloorCardLayout->addWidget(currentFloorCardTitle);
    currentFloorCardLayout->addWidget(currentFloorCardValueLabel_);

    sceneHeaderRow->addLayout(sceneTextColumn, 1);
    sceneHeaderRow->addWidget(currentFloorCard, 0, Qt::AlignTop | Qt::AlignRight);

    doorWidget_ = new ElevatorDoorWidget(sceneShell);
    doorWidget_->setMinimumHeight(560);

    sceneLayout->addLayout(sceneHeaderRow);
    sceneLayout->addWidget(doorWidget_, 1);

    auto* consoleShell = new QFrame(controlPage_);
    consoleShell->setObjectName(QStringLiteral("consoleShell"));
    consoleShell->setMinimumWidth(392);
    consoleShell->setMaximumWidth(430);
    auto* consoleLayout = new QVBoxLayout(consoleShell);
    consoleLayout->setContentsMargins(24, 24, 24, 24);
    consoleLayout->setSpacing(16);

    auto* consoleTitle = new QLabel(QStringLiteral("控制台"), consoleShell);
    consoleTitle->setObjectName(QStringLiteral("consoleTitle"));

    auto* consoleHint = new QLabel(QStringLiteral("当前所在楼层直接在按钮区点亮，目标楼层保持高亮锁定。"), consoleShell);
    consoleHint->setObjectName(QStringLiteral("shaftNote"));
    consoleHint->setWordWrap(true);

    selectedFloorValueLabel_ = new QLabel(QStringLiteral("未选择目标楼层"), consoleShell);
    selectedFloorValueLabel_->setObjectName(QStringLiteral("selectionChip"));
    selectedFloorValueLabel_->setAlignment(Qt::AlignCenter);

    statusValueLabel_ = new QLabel(consoleShell);
    statusValueLabel_->setObjectName(QStringLiteral("statusBox"));
    statusValueLabel_->setWordWrap(true);
    statusValueLabel_->hide();

    auto* buttonWell = new QFrame(consoleShell);
    buttonWell->setObjectName(QStringLiteral("buttonWell"));
    auto* buttonWellLayout = new QVBoxLayout(buttonWell);
    buttonWellLayout->setContentsMargins(16, 16, 16, 16);
    buttonWellLayout->setSpacing(12);

    auto* buttonWellTitle = new QLabel(QStringLiteral("选层"), buttonWell);
    buttonWellTitle->setObjectName(QStringLiteral("panelSectionTitle"));

    floorScrollArea_ = new QScrollArea(buttonWell);
    floorScrollArea_->setWidgetResizable(true);
    floorScrollArea_->setFrameShape(QFrame::NoFrame);
    floorScrollArea_->setObjectName(QStringLiteral("floorScrollArea"));

    floorButtonContainer_ = new QWidget(floorScrollArea_);
    floorButtonContainer_->setObjectName(QStringLiteral("floorButtonContainer"));
    floorButtonLayout_ = new QVBoxLayout(floorButtonContainer_);
    floorButtonLayout_->setContentsMargins(0, 0, 0, 0);
    floorButtonLayout_->setSpacing(12);
    floorButtonLayout_->setAlignment(Qt::AlignTop);

    floorScrollArea_->viewport()->setAutoFillBackground(false);
    floorScrollArea_->viewport()->setStyleSheet(QStringLiteral("background: transparent;"));
    floorButtonContainer_->setStyleSheet(QStringLiteral("background: transparent;"));
    floorScrollArea_->setWidget(floorButtonContainer_);

    buttonWellLayout->addWidget(buttonWellTitle);
    buttonWellLayout->addWidget(floorScrollArea_);

    auto* actionTitle = new QLabel(QStringLiteral("方向确认"), consoleShell);
    actionTitle->setObjectName(QStringLiteral("panelSectionTitle"));

    auto* actionRow = new QHBoxLayout();
    actionRow->setContentsMargins(0, 0, 0, 0);
    actionRow->setSpacing(12);

    upButton_ = new QPushButton(QStringLiteral("▲\n上行"), consoleShell);
    downButton_ = new QPushButton(QStringLiteral("▼\n下行"), consoleShell);
    resetButton_ = new QPushButton(QStringLiteral("重置"), consoleShell);
    upButton_->setObjectName(QStringLiteral("upButton"));
    downButton_->setObjectName(QStringLiteral("downButton"));
    resetButton_->setObjectName(QStringLiteral("resetButton"));

    upButton_->setMinimumHeight(94);
    downButton_->setMinimumHeight(94);
    resetButton_->setMinimumHeight(58);

    actionRow->addWidget(upButton_);
    actionRow->addWidget(downButton_);

    consoleLayout->addWidget(consoleTitle);
    consoleLayout->addWidget(consoleHint);
    consoleLayout->addWidget(selectedFloorValueLabel_);
    consoleLayout->addWidget(buttonWell, 1);
    consoleLayout->addWidget(actionTitle);
    consoleLayout->addLayout(actionRow);
    consoleLayout->addWidget(resetButton_);

    controlLayout->addWidget(sceneShell, 6);
    controlLayout->addWidget(consoleShell, 4);

    central->setStyleSheet(QStringLiteral(R"(
        QWidget#deckSurface {
          background: qradialgradient(cx:0.12, cy:0.12, radius:1.25, fx:0.12, fy:0.12, stop:0 #212933, stop:0.45 #11161c, stop:1 #070a0d);
        }
        QFrame#initCard, QFrame#sceneShell, QFrame#consoleShell {
          background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 rgba(53, 61, 71, 0.96), stop:0.45 rgba(34, 40, 48, 0.96), stop:1 rgba(24, 28, 34, 0.98));
          border: 1px solid rgba(129, 141, 154, 0.34);
          border-radius: 32px;
        }
        QFrame#currentFloorCard {
          background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 rgba(24, 30, 37, 0.98), stop:1 rgba(14, 18, 24, 0.98));
          border: 1px solid rgba(132, 148, 163, 0.34);
          border-radius: 18px;
        }
        QFrame#buttonWell {
          background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 rgba(19, 25, 31, 0.95), stop:1 rgba(12, 16, 21, 0.98));
          border: 1px solid rgba(92, 103, 115, 0.42);
          border-radius: 26px;
        }
        QLabel#initTitle, QLabel#shaftTitle, QLabel#consoleTitle {
          color: #f4f7fa;
          font-family: 'Bahnschrift SemiBold';
          font-size: 28px;
          font-weight: 800;
        }
        QLabel#shaftNote {
          color: #9eabb7;
          font-family: 'Microsoft YaHei UI';
          font-size: 13px;
          font-weight: 600;
        }
        QLabel#panelSectionTitle {
          color: #d7e0e8;
          font-family: 'Bahnschrift SemiBold';
          font-size: 15px;
          font-weight: 800;
          letter-spacing: 1px;
        }
        QLabel#currentFloorCardTitle {
          color: #aab7c4;
          font-family: 'Microsoft YaHei UI';
          font-size: 11px;
          font-weight: 700;
        }
        QLabel#currentFloorCardValue {
          color: #f3d68c;
          font-family: 'Consolas';
          font-size: 34px;
          font-weight: 800;
        }
        QLabel#selectionChip {
          font-family: 'Bahnschrift SemiBold';
        }
        QLabel#infoLabel, QLabel#statusBox {
          font-family: 'Microsoft YaHei UI';
        }
        QSpinBox {
          background: rgba(15, 20, 26, 0.94);
          border: 1px solid rgba(110, 122, 136, 0.55);
          border-radius: 16px;
          padding: 0 14px;
          font-family: 'Bahnschrift';
          font-size: 18px;
          font-weight: 700;
          color: #edf3f8;
        }
        QLabel#initFormLabel {
          color: #f4f7fa;
          font-family: 'Microsoft YaHei UI';
          font-size: 14px;
          font-weight: 700;
        }
        QPushButton#launchButton, QPushButton#upButton, QPushButton#downButton, QPushButton#resetButton {
          border: none;
          border-radius: 22px;
          color: #f9fbff;
          font-family: 'Bahnschrift SemiBold';
          font-size: 22px;
          font-weight: 800;
          padding: 14px 18px;
        }
        QPushButton#launchButton {
          background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #347f84, stop:1 #15464d);
        }
        QPushButton#launchButton:hover {
          background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #43989d, stop:1 #1b535b);
        }
        QPushButton#upButton {
          background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #2b6a70, stop:1 #17363a);
        }
        QPushButton#upButton:hover {
          background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #358289, stop:1 #1b4348);
        }
        QPushButton#downButton {
          background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #9a6a23, stop:1 #51330d);
        }
        QPushButton#downButton:hover {
          background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #b2792a, stop:1 #624013);
        }
        QPushButton#resetButton {
          background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #5c6671, stop:1 #39424d);
          font-size: 20px;
        }
        QPushButton#resetButton:hover {
          background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #6a7580, stop:1 #444e5a);
        }
        QPushButton:disabled {
          background: #404854;
          color: #818c98;
        }
        QScrollArea#floorScrollArea {
          background: transparent;
        }
        QScrollBar:vertical {
          background: transparent;
          width: 9px;
          margin: 6px 0 6px 0;
        }
        QScrollBar::handle:vertical {
          background: rgba(154, 171, 187, 0.32);
          border-radius: 4px;
          min-height: 28px;
        }
        QScrollBar::add-line:vertical,
        QScrollBar::sub-line:vertical {
          height: 0;
        }
    )"));
}

void MainWindow::handleInitialize() {
    const CommandStatus status = controller_.initialize(
        minFloorSpin_->value(),
        maxFloorSpin_->value(),
        startFloorSpin_->value());

    if (status != CommandStatus::Ok) {
        setInitHint(statusText(status), true);
        return;
    }

    timer_.stop();
    dispatchTimer_.stop();
    selectedFloor_.reset();
    pendingDirection_.reset();
    doorSequenceActive_ = false;
    setInitHint(QStringLiteral("初始化完成。"));
    setStatus(QStringLiteral("请在右侧选层，方向键只负责发车。"));
    pages_->setCurrentWidget(controlPage_);
    refreshUi();
    syncDoorWidget(true);

    const int currentFloor = controller_.getState().currentFloor;
    QTimer::singleShot(0, this, [this, currentFloor]() {
        centerFloorInView(currentFloor);
    });
}

void MainWindow::handleUpRequest() {
    queueRequest(Direction::Up);
}

void MainWindow::handleDownRequest() {
    queueRequest(Direction::Down);
}

void MainWindow::handleReset() {
    timer_.stop();
    dispatchTimer_.stop();
    controller_ = ElevatorController();
    selectedFloor_.reset();
    pendingDirection_.reset();
    doorSequenceActive_ = false;

    minFloorSpin_->setValue(1);
    maxFloorSpin_->setValue(10);
    startFloorSpin_->setValue(1);
    syncSpinRanges();

    setInitHint(QStringLiteral("请输入楼层范围和起始楼层。"));
    setStatus(QStringLiteral("请先完成初始化。"));
    pages_->setCurrentWidget(initPage_);
    refreshUi();
    syncDoorWidget(true);
}

void MainWindow::handleFloorSelection(int floor) {
    const ElevatorState state = controller_.getState();
    if (!state.initialized || state.moving || doorSequenceActive_) {
        return;
    }

    selectedFloor_ = floor;

    if (floor == state.currentFloor) {
        setStatus(QStringLiteral("当前已在 %1 层，请改选其他楼层。").arg(floorText(floor)), true);
    } else if (floor > state.currentFloor) {
        setStatus(QStringLiteral("已锁定 %1 层，请按上行键发车。").arg(floorText(floor)));
    } else {
        setStatus(QStringLiteral("已锁定 %1 层，请按下行键发车。").arg(floorText(floor)));
    }

    refreshUi();
}

void MainWindow::advanceSimulation() {
    const ElevatorState before = controller_.getState();
    if (!before.initialized || !before.moving) {
        timer_.stop();
        return;
    }

    controller_.tick();
    const ElevatorState after = controller_.getState();

    if (after.moving) {
        setStatus(QStringLiteral("轿厢正在%1，当前经过 %2 层。").arg(directionText(after.direction), floorText(after.currentFloor)));
    } else {
        timer_.stop();
        selectedFloor_.reset();
        setStatus(QStringLiteral("轿厢已到达 %1 层，请重新选择目标楼层。").arg(floorText(after.currentFloor)));
    }

    refreshUi();

    if (!after.moving && doorWidget_) {
        doorWidget_->animateTo(1.0, kDoorAnimationDurationMs);
    }

    if (after.currentFloor != before.currentFloor) {
        const int currentFloor = after.currentFloor;
        QTimer::singleShot(0, this, [this, currentFloor]() {
            stepFollowFloorInView(currentFloor);
        });
    }
}

void MainWindow::syncSpinRanges() {
    const int low = std::min(minFloorSpin_->value(), maxFloorSpin_->value());
    const int high = std::max(minFloorSpin_->value(), maxFloorSpin_->value());
    startFloorSpin_->setRange(low, high);
}

void MainWindow::queueRequest(Direction direction) {
    const ElevatorState state = controller_.getState();
    if (!state.initialized) {
        setStatus(QStringLiteral("请先完成初始化。"), true);
        return;
    }

    if (state.moving) {
        setStatus(QStringLiteral("电梯运行中，请稍后。"), true);
        return;
    }

    if (!selectedFloor_.has_value()) {
        setStatus(QStringLiteral("请先选择目标楼层。"), true);
        return;
    }

    if (doorSequenceActive_) {
        return;
    }

    doorSequenceActive_ = true;
    pendingDirection_ = direction;

    setStatus(direction == Direction::Up ? QStringLiteral("正在关门，准备上行。")
                                         : QStringLiteral("正在关门，准备下行。"));
    if (doorWidget_) {
        doorWidget_->animateTo(0.0, kDoorAnimationDurationMs);
    }
    dispatchTimer_.start(kDoorAnimationDurationMs);
    refreshUi();
}

void MainWindow::finalizePendingRequest() {
    if (!pendingDirection_.has_value() || !selectedFloor_.has_value()) {
        doorSequenceActive_ = false;
        pendingDirection_.reset();
        refreshUi();
        syncDoorWidget(true);
        return;
    }

    const Direction direction = *pendingDirection_;
    pendingDirection_.reset();
    doorSequenceActive_ = false;

    const CommandStatus status = controller_.submitRequest(direction, *selectedFloor_);
    if (status != CommandStatus::Ok) {
        setStatus(statusText(status), true);
        if (doorWidget_) {
            doorWidget_->animateTo(1.0, kDoorAnimationDurationMs);
        }
        refreshUi();
        return;
    }

    setStatus(direction == Direction::Up ? QStringLiteral("上行指令已发送，轿厢开始上升。")
                                         : QStringLiteral("下行指令已发送，轿厢开始下降。"));
    refreshUi();

    const int currentFloor = controller_.getState().currentFloor;
    QTimer::singleShot(0, this, [this, currentFloor]() {
        centerFloorInView(currentFloor);
    });
    timer_.start();
}

void MainWindow::refreshUi() {
    const ElevatorState state = controller_.getState();
    const bool initialized = state.initialized;
    const bool hasSelection = selectedFloor_.has_value();
    const bool sameFloor = initialized && hasSelection && *selectedFloor_ == state.currentFloor;
    const bool preparingDispatch = initialized && doorSequenceActive_ && pendingDirection_.has_value();
    const bool canChoose = initialized && !state.moving && !doorSequenceActive_;

    upButton_->setEnabled(canChoose && hasSelection && *selectedFloor_ > state.currentFloor);
    downButton_->setEnabled(canChoose && hasSelection && *selectedFloor_ < state.currentFloor);
    resetButton_->setEnabled(initialized || pages_->currentWidget() == controlPage_);

    if (!initialized) {
        currentFloorCardValueLabel_->setText(QStringLiteral("--"));
        currentFloorCardValueLabel_->setStyleSheet(
            QStringLiteral("color: #97a3af; font-family: 'Consolas'; font-size: 34px; font-weight: 800;"));
        selectedFloorValueLabel_->setText(QStringLiteral("未选择目标楼层"));
        selectedFloorValueLabel_->setStyleSheet(selectionChipStyle(0));
    } else if (state.moving) {
        currentFloorCardValueLabel_->setText(floorText(state.currentFloor));
        currentFloorCardValueLabel_->setStyleSheet(
            QStringLiteral("color: #8ff0d9; font-family: 'Consolas'; font-size: 34px; font-weight: 800;"));
        selectedFloorValueLabel_->setText(
            QStringLiteral("当前 %1 层 · 前往 %2 层").arg(floorText(state.currentFloor), floorText(state.targetFloor)));
        selectedFloorValueLabel_->setStyleSheet(selectionChipStyle(1));
    } else {
        currentFloorCardValueLabel_->setText(floorText(state.currentFloor));
        currentFloorCardValueLabel_->setStyleSheet(
            QStringLiteral("color: #f3d68c; font-family: 'Consolas'; font-size: 34px; font-weight: 800;"));
        if (preparingDispatch && hasSelection) {
            selectedFloorValueLabel_->setText(
                QStringLiteral("关门中 · 即将前往 %1 层").arg(floorText(*selectedFloor_)));
            selectedFloorValueLabel_->setStyleSheet(selectionChipStyle(1));
        } else if (sameFloor) {
            selectedFloorValueLabel_->setText(
                QStringLiteral("当前已在 %1 层").arg(floorText(state.currentFloor)));
            selectedFloorValueLabel_->setStyleSheet(selectionChipStyle(2));
        } else if (hasSelection) {
            selectedFloorValueLabel_->setText(
                QStringLiteral("已选目标：%1 层").arg(floorText(*selectedFloor_)));
            selectedFloorValueLabel_->setStyleSheet(selectionChipStyle(1));
        } else {
            selectedFloorValueLabel_->setText(
                QStringLiteral("当前在 %1 层，等待选层").arg(floorText(state.currentFloor)));
            selectedFloorValueLabel_->setStyleSheet(selectionChipStyle(0));
        }
    }

    syncDoorWidget(false);
    rebuildFloorButtons();
}

void MainWindow::syncDoorWidget(bool snapDoor) {
    if (!doorWidget_) {
        return;
    }

    const ElevatorState state = controller_.getState();
    const Direction visualDirection = pendingDirection_.has_value() ? *pendingDirection_ : state.direction;

    doorWidget_->setDirection(state.initialized ? visualDirection : Direction::Idle);
    doorWidget_->setMoving(state.initialized && (state.moving || doorSequenceActive_));

    if (snapDoor) {
        doorWidget_->snapTo(state.moving ? 0.0 : 1.0);
        return;
    }

    if (state.moving && !doorSequenceActive_) {
        doorWidget_->snapTo(0.0);
    }
}

void MainWindow::rebuildFloorButtons() {
    clearLayout(floorButtonLayout_);

    const ElevatorState state = controller_.getState();
    if (!state.initialized) {
        auto* emptyLabel = new QLabel(QStringLiteral("完成初始化后显示楼层按钮。"), floorButtonContainer_);
        emptyLabel->setStyleSheet(QStringLiteral(
            "color: #8995a4;"
            "font-size: 13px;"
            "padding: 14px 6px;"));
        floorButtonLayout_->addWidget(emptyLabel);
        floorButtonLayout_->addStretch();
        return;
    }

    const bool canChoose = !state.moving && !doorSequenceActive_;
    constexpr int kColumns = 2;
    int index = 0;
    QHBoxLayout* rowLayout = nullptr;

    for (int floor = state.maxFloor; floor >= state.minFloor; --floor) {
        if (index % kColumns == 0) {
            auto* row = new QWidget(floorButtonContainer_);
            rowLayout = new QHBoxLayout(row);
            rowLayout->setContentsMargins(0, 0, 0, 0);
            rowLayout->setSpacing(14);
            floorButtonLayout_->addWidget(row);
        }

        const bool isCurrent = floor == state.currentFloor;
        const bool isSelected = selectedFloor_.has_value() && floor == *selectedFloor_;

        auto* cell = new QWidget(floorButtonContainer_);
        auto* cellLayout = new QVBoxLayout(cell);
        cellLayout->setContentsMargins(0, 0, 0, 0);
        cellLayout->setSpacing(6);

        auto* button = new QPushButton(floorText(floor), cell);
        button->setFixedSize(78, 78);
        button->setCursor(canChoose ? Qt::PointingHandCursor : Qt::ArrowCursor);
        button->setProperty("floor", floor);
        button->setStyleSheet(floorButtonStyle(isCurrent, isSelected, canChoose));
        button->setEnabled(canChoose);
        button->setToolTip(
            isCurrent ? QStringLiteral("当前楼层")
                      : (isSelected ? QStringLiteral("已选择的目标楼层") : QStringLiteral("点击选择该楼层")));

        auto* caption = new QLabel(floorButtonCaption(isCurrent, isSelected, state.moving), cell);
        caption->setAlignment(Qt::AlignCenter);
        caption->setStyleSheet(floorButtonCaptionStyle(isCurrent, isSelected));

        connect(button, &QPushButton::clicked, this, [this, floor]() {
            handleFloorSelection(floor);
        });

        cellLayout->addWidget(button, 0, Qt::AlignHCenter);
        cellLayout->addWidget(caption, 0, Qt::AlignHCenter);
        rowLayout->addWidget(cell);
        ++index;
    }

    if (rowLayout && index % kColumns != 0) {
        rowLayout->addStretch();
    }

    floorButtonLayout_->addStretch();
}

QPushButton* MainWindow::findFloorButton(int floor) const {
    if (!floorButtonContainer_) {
        return nullptr;
    }

    const auto buttons = floorButtonContainer_->findChildren<QPushButton*>(QString(), Qt::FindChildrenRecursively);
    for (QPushButton* button : buttons) {
        if (button->property("floor").toInt() == floor) {
            return button;
        }
    }

    return nullptr;
}

void MainWindow::centerFloorInView(int floor) {
    if (!floorScrollArea_ || !floorButtonContainer_) {
        return;
    }

    QScrollBar* bar = floorScrollArea_->verticalScrollBar();
    if (!bar) {
        return;
    }

    if (QLayout* layout = floorButtonContainer_->layout()) {
        layout->activate();
    }
    floorButtonContainer_->adjustSize();
    floorScrollArea_->widget()->adjustSize();

    QPushButton* marker = findFloorButton(floor);
    if (!marker) {
        return;
    }

    int target = marker->y() - (floorScrollArea_->viewport()->height() - marker->height()) / 2;
    target = std::max(bar->minimum(), std::min(target, bar->maximum()));
    bar->setValue(target);
}

void MainWindow::stepFollowFloorInView(int floor) {
    if (!floorScrollArea_ || !floorButtonContainer_) {
        return;
    }

    QScrollBar* bar = floorScrollArea_->verticalScrollBar();
    if (!bar) {
        return;
    }

    if (QLayout* layout = floorButtonContainer_->layout()) {
        layout->activate();
    }
    floorButtonContainer_->adjustSize();
    floorScrollArea_->widget()->adjustSize();

    QPushButton* marker = findFloorButton(floor);
    if (!marker) {
        return;
    }

    const int top = marker->mapTo(floorScrollArea_->viewport(), QPoint(0, 0)).y();
    const int bottom = top + marker->height();
    const int viewportHeight = floorScrollArea_->viewport()->height();
    if (top >= 0 && bottom <= viewportHeight) {
        return;
    }

    const int spacing = floorButtonLayout_ ? std::max(0, floorButtonLayout_->spacing()) : 0;
    const int step = std::max(1, marker->height() + spacing);

    int target = bar->value();
    if (bottom > viewportHeight) {
        target += step;
    } else if (top < 0) {
        target -= step;
    }

    target = std::max(bar->minimum(), std::min(target, bar->maximum()));
    if (target != bar->value()) {
        bar->setValue(target);
    }
}

void MainWindow::setInitHint(const QString& text, bool isError) {
    initHintLabel_->setText(text);
    initHintLabel_->setStyleSheet(hintBoxStyle(isError));
}

void MainWindow::setStatus(const QString& text, bool isError) {
    statusValueLabel_->setText(text);
    statusValueLabel_->setStyleSheet(statusBoxStyle(isError));
}

QString MainWindow::floorText(int floor) const {
    return floor < 0 ? QStringLiteral("负%1").arg(-floor) : QString::number(floor);
}

QString MainWindow::directionText(Direction direction) const {
    switch (direction) {
        case Direction::Up:
            return QStringLiteral("上行");
        case Direction::Down:
            return QStringLiteral("下行");
        case Direction::Idle:
        default:
            return QStringLiteral("静止");
    }
}

QString MainWindow::statusText(CommandStatus status) const {
    switch (status) {
        case CommandStatus::Ok:
            return QStringLiteral("操作成功。");
        case CommandStatus::NotInitialized:
            return QStringLiteral("请先初始化电梯。");
        case CommandStatus::InvalidRange:
            return QStringLiteral("最低楼层不能高于最高楼层。");
        case CommandStatus::StartOutOfRange:
            return QStringLiteral("初始楼层必须在范围内。");
        case CommandStatus::TargetOutOfRange:
            return QStringLiteral("目标楼层不在可达范围内。");
        case CommandStatus::SameFloor:
            return QStringLiteral("目标楼层不能与当前楼层相同。");
        case CommandStatus::DirectionMismatch:
            return QStringLiteral("上行只能选择更高楼层，下行只能选择更低楼层。");
        case CommandStatus::Busy:
            return QStringLiteral("电梯正在运行，请稍后再试。");
        default:
            return QStringLiteral("发生未知错误。");
    }
}

}  // namespace elevator
