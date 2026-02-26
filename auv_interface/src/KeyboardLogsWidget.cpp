#include "KeyboardLogsWidget.h"
#include <QVBoxLayout>
#include <QPainter>
#include <QDateTime>

KeyboardLogsWidget::KeyboardLogsWidget(QWidget *parent)
    : QWidget(parent)
    , m_titleLabel(nullptr)
    , m_logsLabel(nullptr)
{
    setupUI();
    // Display initial value '1' in logs
    addLog("1");
}

void KeyboardLogsWidget::setupUI() {
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(10, 10, 10, 10);
    layout->setSpacing(5);

    m_titleLabel = new QLabel("Keyboard Logs", this);
    m_titleLabel->setStyleSheet(R"(
        color: #00ffff;
        font-size: 14px;
        font-weight: bold;
    )");
    layout->addWidget(m_titleLabel);

    m_logsLabel = new QLabel(this);
    m_logsLabel->setStyleSheet(R"(
        color: #00ff00;
        font-size: 11px;
        background-color: rgba(0, 20, 40, 150);
        border: 1px solid #00ffff;
        border-radius: 3px;
        padding: 5px;
    )");
    m_logsLabel->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    m_logsLabel->setWordWrap(true);
    layout->addWidget(m_logsLabel);

    layout->addStretch();
    setMinimumWidth(200);
    setMaximumWidth(250);
}

void KeyboardLogsWidget::addLog(const QString &logMessage) {
    m_logs.prepend(logMessage);
    if (m_logs.size() > MAX_LOGS) {
        m_logs.removeLast();
    }
    updateDisplay();
}

void KeyboardLogsWidget::clearLogs() {
    m_logs.clear();
    updateDisplay();
}

void KeyboardLogsWidget::updateDisplay() {
    QString displayText;
    for (const auto &log : m_logs) {
        displayText += log + "\n";
    }
    m_logsLabel->setText(displayText);
}

void KeyboardLogsWidget::paintEvent(QPaintEvent *event) {
    QWidget::paintEvent(event);
}
