#ifndef FOLDERPROCESSOR_H
#define FOLDERPROCESSOR_H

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

        /**
         * @brief The folderMetadata class - contains metadata of the folder and metadata
         * of all files within it
         */
        struct folderMetadata {
            QFileInfo folderMeta;
            QFileInfoList filesMeta;
        };

        /**
         * @brief processDirAsync - processes the given directory for folderMetadata
         * @param dir - given directory
         */
        void processDirAsync(const QString dir);

    signals:
        /**
         * @brief dirProcessDone - emitted by processDirAsync on success
         * @param folderNamesToMetadata - pased by the signal
         */
        void dirProcessDone(const QMap<QString,
                            FolderProcessor::folderMetadata> &folderNamesToMetadata);

        /**
         * @brief success - emitted on processing success
         * @param msg - message to send
         */
        void success(const QString msg);

        /**
         * @brief failure - emitted on processing failure
         * @param msg - message to send
         */
        void failure(const QString msg);

        /**
         * @brief canDelete - emitted when processor is safe for deletion
         */
        void canDelete();
};

#endif // FOLDERPROCESSOR_H
