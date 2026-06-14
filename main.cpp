#include <QCoreApplication>
#include <QStringList>
#include <QTextStream>

#include <chrono>
#include <thread>

#include "filewatcher.h"
#include "logger.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    QTextStream out(stdout);
    QTextStream in(stdin);

    // Пути к файлам берём из аргументов командной строки...
    QStringList paths;
    for (int i = 1; i < argc; ++i)
        paths << QString::fromLocal8Bit(argv[i]);

    // ...или запрашиваем у пользователя
    if (paths.isEmpty())
    {
        out << "Enter file paths (separated by spaces): " << Qt::flush;
        paths = in.readLine().split(' ', Qt::SkipEmptyParts);
    }

    if (paths.isEmpty())
    {
        out << "No files specified for monitoring." << Qt::endl;
        return 1;
    }

    FileWatcher watcher;
    Logger      logger;

    // Сигнально-слотовые соединения: события FileWatcher -> вывод Logger
    QObject::connect(&watcher, &FileWatcher::fileExists,
                     &logger,  &Logger::onFileExists);
    QObject::connect(&watcher, &FileWatcher::fileChanged,
                     &logger,  &Logger::onFileChanged);
    QObject::connect(&watcher, &FileWatcher::fileNotExists,
                     &logger,  &Logger::onFileNotExists);

    for (const QString &path : paths)
        watcher.addFile(path);

    out << "Monitoring started. Press Ctrl+C to exit." << Qt::endl;

    // Бесконечный цикл: обновляем состояние каждые 100 миллисекунд
    while (true)
    {
        watcher.checkFiles();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    return 0;
}
