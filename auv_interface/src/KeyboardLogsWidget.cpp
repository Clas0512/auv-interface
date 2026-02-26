#include "KeyboardLogsWidget.h"
#include "DatabaseManager.h"
#include <QVBoxLayout>
#include <QPainter>
#include <QDateTime>

KeyboardLogsWidget::KeyboardLogsWidget(QWidget *parent)
    : QWidget(parent)
    , m_titleLabel(nullptr)
    , m_logsLabel(nullptr)
{
    setupUI();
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
    // Format log with timestamp
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString formattedLog = QString("[%1] %2").arg(timestamp, logMessage);
    m_logs.prepend(formattedLog);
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

void KeyboardLogsWidget::loadLogsFromDatabase(DatabaseManager *dbManager) {
    if (!dbManager) return;
    
    // Clear current logs
    m_logs.clear();
    
    // Load logs from database (get last 10)
    auto logs = dbManager->getLogs(MAX_LOGS);
    
    // Add logs in reverse order (most recent first)
    for (int i = logs.size() - 1; i >= 0; --i) {
        const auto &log = logs[i];
        QString logEntry = QString("[%1] %2")
            .arg(log.timestamp.toString("hh:mm:ss"))
            .arg(log.keyName);
        m_logs.append(logEntry);
    }
    
    updateDisplay();
}

void KeyboardLogsWidget::paintEvent(QPaintEvent *event) {
    QWidget::paintEvent(event);
}
