#include "folderprocessor.h"

#include <QWidget>
#include <QThreadPool>
#include <QDir>
#include <QFileInfoList>
#include <QFileInfo>
#include <QMap>
#include <QImageReader>
#include <QMetaObject>
#include <QSettings>

FolderProcessor::FolderProcessor(QWidget *parent) : QObject(parent) {}

void FolderProcessor::processDirAsync(const QString dir){

    QThreadPool::globalInstance()->start([this, dir](){

        QDir qdir(dir);

        if (dir.isEmpty() || !qdir.exists()) {

            QMetaObject::invokeMethod(this, [this](){

                emit failure("Directory does not exists.");
            }, Qt::QueuedConnection);
            return;
        }

        QStringList formats;
        for (QByteArray format : QImageReader::supportedImageFormats()) {
            formats.append("*." + QString::fromLatin1(format));
        }

        QFileInfoList folders = qdir.entryInfoList(QDir::AllDirs | QDir::NoDotAndDotDot);
        QMap<QString, FolderProcessor::folderMetadata> folderNamesToMetadata;

        for (QFileInfo folder : folders){

            //qDebug() << "Found folder" << folder.fileName() << "in" << folder.absoluteFilePath();

            QDir fdir(folder.absoluteFilePath());
            QFileInfoList files = fdir.entryInfoList(formats, QDir::Files, QDir::Name);

            // skip empty folders based on settings
            QSettings settings;
            if (!settings.value("settings/showEmptyDir").toBool() && files.isEmpty()) continue;

            for (QFileInfo file : files) {

                //qDebug() << "Found file" << file.fileName();
            }

            folderMetadata metadata;
            metadata.folderMeta = folder;
            metadata.filesMeta = files;
            folderNamesToMetadata.insert(folder.fileName(), metadata);
        }

        if (!folderNamesToMetadata.empty()){

            QMetaObject::invokeMethod(this, [this, folderNamesToMetadata](){

                emit dirProcessDone(folderNamesToMetadata);
                emit success("Found " + QString::number(folderNamesToMetadata.size()) + " folders.");
                emit canDelete();
            }, Qt::QueuedConnection);
        }
        else {

            QMetaObject::invokeMethod(this, [this](){

                emit failure("No folders found.");
            }, Qt::QueuedConnection);
        }
    });
}












