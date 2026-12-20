#ifndef FOLDERPROCESSOR_H
#define FOLDERPROCESSOR_H

#include <QObject>
#include <QFileInfo>
#include <QFileInfoList>
#include <QMap>

/**
 * @brief The FolderProcessor class - handles asynchronous reading and parsing
 * of folder information
 */
class FolderProcessor : public QObject {
    Q_OBJECT
    public:
        explicit FolderProcessor(QWidget *parent = nullptr);

        struct folderMetadata {
            QFileInfo folderMeta;
            QFileInfoList filesMeta;
        };

        void processDirAsync(const QString dir);

    signals:
        void dirProcessDone(const QMap<QString,
                            FolderProcessor::folderMetadata> &folderNamesToMetadata);

        void success(const QString msg);
        void failure(const QString msg);
        void canDelete();
};

#endif // FOLDERPROCESSOR_H
