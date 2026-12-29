#include "folderwindow.h"
#include "settingsdialog.h"
#include "viewchangedialog.h"

#include <QModelIndex>
#include <QPushButton>
#include <QLabel>
#include <QListView>
#include <QStandardItemModel>
#include <QSettings>
#include <QTimer>
#include <QFrame>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileInfo>
#include <QFileInfoList>
#include <QStatusBar>
#include <QThreadPool>
#include <QDesktopServices>
#include <QUrl>

FolderWindow::FolderWindow(QModelIndex index, QWidget *parent) : QMainWindow (parent) {

    QSettings settings;
    settings.beginGroup("galleryWindow");

    resize(
        settings.value("width").toInt(),
        settings.value("height").toInt()
    );

    model = new QStandardItemModel(this);
    delegate = new FileCardDelegate(this);

    manager = new RenderManager(this);

    connect(manager, &RenderManager::verifyIndecesToRender,
                delegate, &FileCardDelegate::indecesToVerify);
    connect(delegate, &FileCardDelegate::indecesToRender,
                manager, &RenderManager::confirmIndecesToRender);
    connect(manager, &RenderManager::renderedItemReady,
                delegate, &FileCardDelegate::cacheRenderedItem);
    connect(this, &FolderWindow::modelDataModified,
                manager, &RenderManager::startRenderTimer);
    connect(delegate, &FileCardDelegate::sizeHintChanged,
                manager, [this](const QModelIndex &index){
                    if (index.isValid()) return;
                    QTimer::singleShot(500, [this](){
                        manager->startRenderTimer();
                    });
                }
    );

    QFrame *mainFrame = new QFrame(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(mainFrame);

        QFrame *topBarFrame = new QFrame(mainFrame);
        topBarFrame->setFrameStyle(QFrame::StyledPanel | QFrame::Plain);
        QHBoxLayout *topBarLayout = new QHBoxLayout(topBarFrame);
        topBarLayout->setContentsMargins(5, 5, 5, 5);

            openFolderBtn = new QPushButton(QIcon(":/icons/folder-light.svg"), "", topBarFrame);
            openFolderBtn->setToolTip("Open Folder");
            connect(openFolderBtn, &QPushButton::clicked,
                        this, &FolderWindow::openFolder);

            currentDirLabel = new QLabel(index.data(Qt::UserRole).value<QFileInfo>().fileName(), topBarFrame);
            currentDirLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
            currentDirLabel->setCursor(Qt::IBeamCursor);
            currentDirLabel->setStyleSheet("border-bottom: 1px solid #999999; border-radius: 0px;");

            QFrame *vline = new QFrame(topBarFrame);
            vline->setFrameStyle(QFrame::VLine | QFrame::Sunken);

            filterBtn = new QPushButton(QIcon(":/icons/filter-light.svg"), "", mainFrame);
            filterBtn->setToolTip("Filter");

            viewChangeBtn = new QPushButton(QIcon(":/icons/view-light.svg"), "", mainFrame);
            viewChangeBtn->setToolTip("Change View");
            connect(viewChangeBtn, &QPushButton::clicked,
                        this, &FolderWindow::openViewChange);

            QFrame *vline2 = new QFrame(topBarFrame);
            vline2->setFrameStyle(QFrame::VLine | QFrame::Sunken);

            settingsBtn = new QPushButton(QIcon(":icons/settings-light.svg"), "", mainFrame);
            settingsBtn->setToolTip("Settings");
            connect(settingsBtn, &QPushButton::clicked,
                        this, &FolderWindow::openSettings);

        topBarLayout->addWidget(openFolderBtn, 0);
        topBarLayout->addWidget(currentDirLabel, 1);
        topBarLayout->addWidget(vline, 0);
        topBarLayout->addWidget(filterBtn, 0);
        topBarLayout->addWidget(viewChangeBtn, 0);
        topBarLayout->addWidget(vline2, 0);
        topBarLayout->addWidget(settingsBtn, 0);

        QFrame *galleryFrame = new QFrame(mainFrame);
        QVBoxLayout *galleryLayout = new QVBoxLayout(galleryFrame);
        galleryLayout->setContentsMargins(0, 0, 0, 0);

            filesLstView = new QListView(galleryFrame);
            filesLstView->setModel(model);
            filesLstView->setItemDelegate(delegate);
            filesLstView->setViewMode(QListView::IconMode);
            filesLstView->setResizeMode(QListView::Adjust);
            filesLstView->setDragEnabled(false);
            filesLstView->setEditTriggers(QListView::NoEditTriggers);
            filesLstView->setMouseTracking(true);

            scrollbar = new AdaptiveScrollbar(this);
            filesLstView->setVerticalScrollBar(scrollbar);
            scrollbar->readSettings();

            filesLstView->installEventFilter(this);
            connect(filesLstView, &QListView::entered,
                        delegate, [this](QModelIndex index){
                            this->showMessage(
                                index.data(Qt::UserRole + 1).value<QFileInfoList>().first().fileName()
                            );
                        }
            );
            connect(filesLstView, &QListView::clicked,
                        this, &FolderWindow::openFile);

            manager->initView(filesLstView);
            manager->setMode(RenderManager::FILES);
            connect(filesLstView->verticalScrollBar(), &QScrollBar::valueChanged,
                        manager, &RenderManager::startRenderTimer);
            connect(delegate, &FileCardDelegate::indexUpdated,
                        filesLstView, [this](QPersistentModelIndex index){
                            if (index.isValid()) {
                                filesLstView->update(QModelIndex(index));
                            }
                        }
            );

        galleryLayout->addWidget(filesLstView, 1);

    mainLayout->addWidget(topBarFrame, 0);
    mainLayout->addWidget(galleryFrame, 1);

    setCentralWidget(mainFrame);
    statusBar()->showMessage(
        "Showing " + QString::number(index.data(Qt::UserRole + 1).value<QFileInfoList>().size()) + " items."
    );

    setWindowTitle(index.data(Qt::UserRole).value<QFileInfo>().fileName());

    if (settings.value("maximize").toBool()) showMaximized();
    settings.endGroup();

    initModelDataAsync(index);
}

void FolderWindow::showMessage(const QString msg) {

    statusBar()->showMessage(msg);
}

void FolderWindow::openFolder() {

    QStandardItem *item = model->item(0);

    if (item) {

        QDesktopServices::openUrl(
            QUrl::fromLocalFile(item->data(Qt::UserRole + 1).value<QFileInfoList>().first().absolutePath())
        );
    }
}

void FolderWindow::openSettings() {

    SettingsDialog *dialog = new SettingsDialog(this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);

    connect(dialog, &SettingsDialog::success,
                this, &FolderWindow::showMessage);
    connect(dialog, &SettingsDialog::settingsChanged,
                delegate, &FileCardDelegate::readSettings);
    connect(dialog, &SettingsDialog::settingsChanged,
                scrollbar, &AdaptiveScrollbar::readSettings);

    dialog->exec();
}

void FolderWindow::initModelDataAsync(const QModelIndex index) {

    if (!model) {
        qDebug() << "Model not initiated?";
        return;
    }

    QThreadPool::globalInstance()->start([this, index](){

        model->clear();

        QFileInfoList filesMetadata = index.data(Qt::UserRole + 1).value<QFileInfoList>();

        for (QFileInfo fileMetadata : filesMetadata) {

            QFileInfoList file = {fileMetadata};

            QStandardItem *item = new QStandardItem();
            item->setData(QVariant::fromValue(file), Qt::UserRole + 1);

            model->appendRow(item);
        }
        emit modelDataModified();
    }, Qt::QueuedConnection);
}

void FolderWindow::openViewChange() {

    ViewChangeDialog *dialog = new ViewChangeDialog(this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);

    connect(dialog, &ViewChangeDialog::success,
                this, &FolderWindow::showMessage);
    connect(dialog, &ViewChangeDialog::settingsChanged,
                delegate, &FileCardDelegate::readSettings);
    connect(dialog, &ViewChangeDialog::settingsChanged,
                scrollbar, &AdaptiveScrollbar::readSettings);

    dialog->exec();
}

void FolderWindow::openFile(const QModelIndex &index) {

    if (index.isValid()) {

        QDesktopServices::openUrl(
            QUrl::fromLocalFile(index.data(Qt::UserRole + 1).value<QFileInfoList>().first().absoluteFilePath())
        );
    }
}






