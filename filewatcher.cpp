#include "filewatcher.h"

#include <QFileInfo>

FileWatcher::FileWatcher(QObject *parent)
    : QObject(parent)
{
}

void FileWatcher::addFile(const QString &path)
{
    FileState state;
    state.path = path;
    m_files.append(state);
}

void FileWatcher::checkFiles()
{
    for (FileState &state : m_files)
    {
        // QFileInfo создаётся заново, чтобы получить актуальные данные
        QFileInfo info(state.path);
        const bool   exists = info.exists() && info.isFile();
        const qint64 size   = exists ? info.size() : 0;

        // 1. Первая проверка — выводим начальное состояние
        if (state.firstCheck)
        {
            state.firstCheck = false;
            state.exists     = exists;
            state.size       = size;

            if (exists)
                emit fileExists(state.path, size);   // файл существует
            else
                emit fileNotExists(state.path);      // файл не существует
            continue;
        }

        // 2. Изменилось существование файла (появился / удалён)
        if (exists != state.exists)
        {
            state.exists = exists;
            state.size   = size;

            if (exists)
                emit fileExists(state.path, size);   // файл появился
            else
                emit fileNotExists(state.path);      // файл удалён
            continue;
        }

        // 3. Файл существует, но изменился его размер
        if (exists && size != state.size)
        {
            state.size = size;
            emit fileChanged(state.path, size);      // файл был изменён
        }
    }
}
