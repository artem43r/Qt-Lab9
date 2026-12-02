#pragma once
#include <QHash>
#include <QList>
#include <QMutex>
#include <QObject>
#include <QPair>
#include <QString>

class FileParser : public QObject {
    Q_OBJECT
  public:
    explicit FileParser(QObject *parent = nullptr);
    QList<QPair<QString, int>> topWords(int limit) const;
    void cancel();
    void prepare();

  public slots:
    void parse(const QString &filePath);

  signals:
    void progressChanged(int percent);
    void finished(qint64 totalWords, int uniqueWords, qint64 elapsedMs);
    void cancelled();
    void errorOccurred(const QString &message);

  private:
    static void mergeCounts(QHash<QString, int> &dst, const QHash<QString, int> &src);
    mutable QMutex m_mutex;
    QHash<QString, int> m_counts;
    bool m_cancelRequested = false;
};
