#pragma once

#include <QWidget>
#include <QLabel>
#include <QList>

class DatabaseManager;

class KeyboardLogsWidget : public QWidget {
    Q_OBJECT

public:
    explicit KeyboardLogsWidget(QWidget *parent = nullptr);

    void addLog(const QString &logMessage);
    void clearLogs();
    void loadLogsFromDatabase(DatabaseManager *dbManager);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void setupUI();
    void updateDisplay();

    QLabel *m_titleLabel;
    QLabel *m_logsLabel;
    QList<QString> m_logs;
    static constexpr int MAX_LOGS = 10;
};
