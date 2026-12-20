#include <QDir>
#include "folderprocessor.h"

int main (int argc, char *argv[]) {

    FolderProcessor processor;
    processor.processDirAsync(QString("C:\\Qt"));
}