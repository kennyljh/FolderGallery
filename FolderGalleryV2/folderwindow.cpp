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
    proxy = new QSortFilterProxyModel(this);
    delegate = new FileCardDelegate(this);

    manager = new RenderManager(this);

    connect(manager, &RenderManager::verifyIndecesToRender,
                delegate, &FileCardDelegate::indecesToVerify);
    connect(delegate, &FileCardDelegate::indecesToRender,
                manager, &RenderManager::confirmIndecesToRender);
    connect(manager, &RenderManager::renderedItemReady,
                delegate, &FileCardDelegate::cacheRenderedItem);
    connect(this, &FolderWindow::modelDataModified,
                this, [this](){
                    initProxy();
                    manager->startRenderTimer();
                }
    );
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
            connect(filterBtn, &QPushButton::clicked,
                        this, &FolderWindow::openFilter);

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

    filterDialog = new FilterDialog(this);
    connect(filterDialog, &FilterDialog::sortByName,
                this, &FolderWindow::startSortByName);
    connect(filterDialog, &FilterDialog::sortByDate,
                this, &FolderWindow::startSortByDate);
    connect(filterDialog, &FilterDialog::filterByName,
                this, &FolderWindow::startFilterByName);

    nameFilterTimer = new QTimer(this);
    nameFilterTimer->setSingleShot(true);
    connect(nameFilterTimer, &QTimer::timeout,
                this, [this](){
                    manager->startRenderTimer();
                }
    );

    if (settings.value("maximize").toBool()) showMaximized();
    settings.endGroup();

    initModelDataAsync(index);
}

void FolderWindow::initProxy() {

    proxy->setSourceModel(model);
    proxy->setDynamicSortFilter(true);
    proxy->setFilterCaseSensitivity(Qt::CaseInsensitive);
    proxy->setFilterRole(Qt::UserRole + 2);
    proxy->setFilterKeyColumn(0);
    filesLstView->setModel(proxy);
}

bool FolderWindow::isModelEmpty() {

    return model->rowCount() == 0 ? true : false;
}

void FolderWindow::resetModels() {

    proxy->setSourceModel(nullptr);
    proxy->setFilterRole(Qt::DisplayRole);
    proxy->setSortRole(Qt::DisplayRole);
    filesLstView->setModel(model);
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

    resetModels();

    QThreadPool::globalInstance()->start([this, index](){

        model->clear();

        QFileInfoList filesMetadata = index.data(Qt::UserRole + 1).value<QFileInfoList>();

        for (QFileInfo fileMetadata : filesMetadata) {

            QFileInfoList file = {fileMetadata};

            QStandardItem *item = new QStandardItem();
            item->setData(QVariant::fromValue(file), Qt::UserRole + 1);
            item->setData(QVariant::fromValue(fileMetadata.fileName()), Qt::UserRole + 2);
            item->setData(QVariant::fromValue(fileMetadata.birthTime()), Qt::UserRole + 3);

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

void FolderWindow::openFilter() {

    filterDialog->show();

    QPointF point = filterBtn->mapToGlobal(QPoint(filterBtn->width() / 2, filterBtn->height()));
    point.setX(point.x() - filterDialog->width() / 2);
    point.setY(point.y() + 10);

    filterDialog->move(point.toPoint());
}

void FolderWindow::startSortByName(bool nameAscend) {

    if (isModelEmpty()) return;

    qDebug() << "Name sort" << nameAscend;
    proxy->setSortRole(Qt::UserRole + 2);
    nameAscend ? proxy->sort(0, Qt::AscendingOrder) : proxy->sort(0, Qt::DescendingOrder);

    manager->startRenderTimer();
}

void FolderWindow::startSortByDate(bool dateAscend) {

    if (isModelEmpty()) return;

    qDebug() << "Date sort" << dateAscend;
    proxy->setSortRole(Qt::UserRole + 3);
    dateAscend ? proxy->sort(0, Qt::AscendingOrder) : proxy->sort(0, Qt::DescendingOrder);

    manager->startRenderTimer();
}

void FolderWindow::startFilterByName(QString name) {

    if (isModelEmpty()) return;

    qDebug() << "Name filter" << name;
    proxy->setFilterFixedString(name);
    nameFilterTimer->start(500);
}




