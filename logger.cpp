#include "logger.h"

Logger::Logger(QObject *parent)
    : QObject(parent)
    , m_out(stdout)
{
}

// Ситуация 1: файл существует — выводим факт существования и размер
void Logger::onFileExists(const QString &path, qint64 size)
{
    if (size > 0)
    {
        m_out << "File \"" << path << "\" exists. Size: "
              << size << " bytes." << Qt::endl;
    }
    else
    {
        m_out << "File \"" << path << "\" exists. File is empty." << Qt::endl;
    }
}

// Ситуация 2: файл существует и был изменён
void Logger::onFileChanged(const QString &path, qint64 size)
{
    m_out << "File \"" << path << "\" exists. File has been modified! Size: "
          << size << " bytes." << Qt::endl;
}

// Ситуация 3: файл не существует
void Logger::onFileNotExists(const QString &path)
{
    m_out << "File \"" << path << "\" does not exist!" << Qt::endl;
}
