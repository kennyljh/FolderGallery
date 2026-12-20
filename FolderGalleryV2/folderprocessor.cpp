#include "folderprocessor.h"

#include <QWidget>
#include <QThreadPool>
#include <QDir>
#include <QFileInfoList>
#include <QFileInfo>
#include <QMap>
#include <QImageReader>

FolderProcessor::FolderProcessor(QWidget *parent) : QObject(parent) {}

void FolderProcessor::processDirAsync(const QString dir){

    QDir qdir(dir);
    QFileInfoList folders = qdir.entryInfoList(QDir::AllDirs | QDir::NoDotAndDotDot);

    QMap<QString, FolderProcessor::folderMetadata> folderNamesToMetadata;

    QStringList formats;
    for (QByteArray format : QImageReader::supportedImageFormats()) {
        formats.append("*." + QString::fromLatin1(format));
    }

    for (QFileInfo folder : folders){

        qDebug() << "Found folder" << folder.fileName() << "in" << folder.absoluteFilePath();

        QDir fdir(folder.absoluteFilePath());
        QFileInfoList files = fdir.entryInfoList(formats, QDir::Files, QDir::Name);

        for (QFileInfo file : files) {

            qDebug() << "Found file" << file.fileName();
        }
    }
}