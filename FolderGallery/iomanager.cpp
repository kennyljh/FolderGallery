#include "iomanager.h"

#include <QObject>
#include <QWidget>
#include <QDir>
#include <QThreadPool>
#include <QFileInfo>
#include <QFileInfoList>
#include <QMap>
#include <QImageReader>

IOManager::IOManager(QWidget *parent) : QObject(parent) {}

void IOManager::processDirAsync(const QString &absolutePath){

    QThreadPool::globalInstance()->start([this, absolutePath]() {

        if (absolutePath.isEmpty() || !QDir(absolutePath).exists()){

            QMetaObject::invokeMethod(this, [this](){
                emit IOFailure("Directory does not exists.");
                emit safeToDelete();
            }, Qt::QueuedConnection);
            return;
        }

        QMap<QString, folderBundle> namesToFolderBundles;

        QDir dir(absolutePath);
        QFileInfoList folderList = dir.entryInfoList(QDir::AllDirs |
                                                     QDir::NoDotAndDotDot,
                                                     QDir::Name);

        for (auto &folder : folderList){

            QDir folderDir(folder.absoluteFilePath());
            QFileInfoList fileList = folderDir.entryInfoList(QDir::Files,
                                                             QDir::Name);

            // trim empty folders
            if (fileList.isEmpty()) {
                qDebug() << "Trimmed empty folder: " + folder.baseName();
                continue;
            }

            // trim folders that do not contain supported image
            bool containsImage = false;
            for (const auto &file : fileList){
                if (QImageReader::supportedImageFormats().contains(file.suffix())){
                    containsImage = true;
                    break;
                }
            }
            if (!containsImage){
                qDebug() << "Trimmed folder for not containing images: " + folder.baseName();
                continue;
            }

            folderBundle bundle;
            bundle.folderInfo = folder;
            bundle.filesInfos = fileList;

            namesToFolderBundles.insert(folder.baseName(), bundle);

            qDebug() << "Found folder: " + folder.baseName() + " with " +
                        QString::number(fileList.size()) + " files";
        }

        QMetaObject::invokeMethod(this, [this, namesToFolderBundles](){

            dirProcessDone(namesToFolderBundles);
            emit IOSuccess("Found " + QString::number(namesToFolderBundles.keys().size()) +
                            " folders.");
            emit safeToDelete();
        }, Qt::QueuedConnection);
    });
}















