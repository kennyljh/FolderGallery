#include "gallerywindow.h"

#include <QWidget>
#include <QPushButton>
#include <QFrame>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QListWidget>

GalleryWindow::GalleryWindow(QWidget *parent) : QMainWindow(parent) {

    resize(1280, 720);

    QFrame *mainFrame = new QFrame(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(mainFrame);

        QFrame *topBarFrame = new QFrame(mainFrame);
        topBarFrame->setFrameStyle(QFrame::StyledPanel | QFrame::Plain);
        QHBoxLayout *topBarLayout = new QHBoxLayout(topBarFrame);
        topBarLayout->setContentsMargins(5, 5, 5, 5);

            browseFolderBtn = new QPushButton(QIcon(":/icons/folder-light.svg"), "", topBarFrame);
            browseFolderBtn->setToolTip("Select Directory");

            currentDirLnEdt = new QLineEdit(topBarFrame);
            currentDirLnEdt->setPlaceholderText("No directory selected");

            searchBtn = new QPushButton(QIcon(":/icons/search-light.svg"), "", mainFrame);
            searchBtn->setToolTip("Search Directory");

            QFrame *vline = new QFrame(topBarFrame);
            vline->setFrameStyle(QFrame::VLine | QFrame::Sunken);

            filterBtn = new QPushButton(QIcon(":/icons/filter-light.svg"), "", mainFrame);
            filterBtn->setToolTip("Filter");

            viewChangeBtn = new QPushButton(QIcon(":/icons/view-light.svg"), "", mainFrame);
            viewChangeBtn->setToolTip("Change View");

            QFrame *vline2 = new QFrame(topBarFrame);
            vline2->setFrameStyle(QFrame::VLine | QFrame::Sunken);

            settingsBtn = new QPushButton(QIcon(":icons/settings-light.svg"), "", mainFrame);
            settingsBtn->setToolTip("Settings");

        topBarLayout->addWidget(browseFolderBtn, 0);
        topBarLayout->addWidget(currentDirLnEdt, 1);
        topBarLayout->addWidget(searchBtn, 0);
        topBarLayout->addWidget(vline, 0);
        topBarLayout->addWidget(filterBtn, 0);
        topBarLayout->addWidget(viewChangeBtn, 0);
        topBarLayout->addWidget(vline2, 0);
        topBarLayout->addWidget(settingsBtn, 0);

        QFrame *galleryFrame = new QFrame(mainFrame);
        QVBoxLayout *galleryLayout = new QVBoxLayout(galleryFrame);
        galleryLayout->setContentsMargins(0, 0, 0, 0);

            foldersLstWdgt = new QListWidget(galleryFrame);

        galleryLayout->addWidget(foldersLstWdgt, 1);

    mainLayout->addWidget(topBarFrame, 0);
    mainLayout->addWidget(galleryFrame, 1);

    setCentralWidget(mainFrame);
}
