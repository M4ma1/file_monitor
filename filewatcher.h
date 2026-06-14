#ifndef FILEWATCHER_H
#define FILEWATCHER_H

#include <QObject>
#include <QString>
#include <QVector>

// Состояние одного наблюдаемого файла
struct FileState
{
    QString path;            // путь к файлу
    bool    exists     = false; // существовал ли файл при последней проверке
    qint64  size       = 0;     // размер при последней проверке
    bool    firstCheck = true;  // первая проверка (начальное состояние)
};

// Класс, выполняющий слежение за списком файлов.
// При изменении состояния файла испускает соответствующий сигнал.
class FileWatcher : public QObject
{
    Q_OBJECT
public:
    explicit FileWatcher(QObject *parent = nullptr);

    // Добавить файл в список наблюдения
    void addFile(const QString &path);

    // Проверить состояние всех файлов (вызывается в цикле каждые 100 мс)
    void checkFiles();

signals:
    // Файл существует (начальное состояние или файл появился)
    void fileExists(const QString &path, qint64 size);
    // Файл существует и был изменён (изменился размер)
    void fileChanged(const QString &path, qint64 size);
    // Файл не существует (начальное состояние или файл удалён)
    void fileNotExists(const QString &path);

private:
    QVector<FileState> m_files; // наблюдаемые файлы
};

#endif // FILEWATCHER_H
