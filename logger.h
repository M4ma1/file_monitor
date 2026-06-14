#ifndef LOGGER_H
#define LOGGER_H

#include <QObject>
#include <QString>
#include <QTextStream>

// Класс-наблюдатель: слоты принимают сигналы FileWatcher
// и выводят сообщения на консоль через QTextStream.
class Logger : public QObject
{
    Q_OBJECT
public:
    explicit Logger(QObject *parent = nullptr);

public slots:
    void onFileExists(const QString &path, qint64 size);
    void onFileChanged(const QString &path, qint64 size);
    void onFileNotExists(const QString &path);

private:
    QTextStream m_out; // поток вывода на консоль (stdout)
};

#endif // LOGGER_H
