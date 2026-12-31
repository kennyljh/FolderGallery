#include "gallerywindow.h"
#include "folderprocessor.h"
#include "settingsdialog.h"
#include "viewchangedialog.h"
#include "filterdialog.h"

#include <QPushButton>
#include <QFrame>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QStatusBar>
#include <QFileDialog>
#include <QSettings>
#include <QResizeEvent>
#include <QCloseEvent>
#include <QEvent>
#include <QListView>
#include <QStandardItemModel>
#include <QStandardItem>
#include <QVariant>
#include <QThreadPool>
#include <QMetaObject>
#include <QImageReader>
#include <QImage>
#include <QPixmap>
#include <QIcon>
#include <QScrollBar>
#include <QPersistentModelIndex>
#include <QTimer>
#include <QModelIndex>
#include <QPointF>

GalleryWindow::GalleryWindow(QWidget *parent) : QMainWindow(parent) {

    QSettings settings;
    settings.beginGroup("galleryWindow");

    resize(
        settings.value("width").toInt(),
        settings.value("height").toInt()
    );

    model = new QStandardItemModel(this);
    proxy = new QSortFilterProxyModel(this);
    delegate = new FolderCardDelegate(this);

    manager = new RenderManager(this);

    connect(manager, &RenderManager::verifyIndecesToRender,
                delegate, &FolderCardDelegate::indecesToVerify);
    connect(delegate, &FolderCardDelegate::indecesToRender,
                manager, &RenderManager::confirmIndecesToRender);
    connect(manager, &RenderManager::renderedItemReady,
                delegate, &FolderCardDelegate::cacheRenderedItem);
    connect(this, &GalleryWindow::modelDataModified,
                this, [this](){
                    initProxy();
                    manager->startRenderTimer();
                }
    );
    connect(delegate, &FolderCardDelegate::sizeHintChanged,
                manager, [this](){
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

            browseFolderBtn = new QPushButton(QIcon(":/icons/folder-light.svg"), "", topBarFrame);
            browseFolderBtn->setToolTip("Select Directory");
            connect(browseFolderBtn, &QPushButton::clicked,
                        this, &GalleryWindow::browseFolder);

            currentDirLnEdt = new QLineEdit(topBarFrame);
            currentDirLnEdt->setPlaceholderText("No directory selected");
            currentDirLnEdt->setText(settings.value("lastDir").toString());
            connect(currentDirLnEdt, &QLineEdit::returnPressed,
                        this, &GalleryWindow::searchDir);

            searchBtn = new QPushButton(QIcon(":/icons/search-light.svg"), "", mainFrame);
            searchBtn->setToolTip("Search Directory");
            connect(searchBtn, &QPushButton::clicked,
                        this, &GalleryWindow::searchDir);
            connect(searchBtn, &QPushButton::clicked,
                        this, [this](){
                            filterDialog->accept();
                            filterDialog->reset();
                        }
            );

            QFrame *vline = new QFrame(topBarFrame);
            vline->setFrameStyle(QFrame::VLine | QFrame::Sunken);

            filterBtn = new QPushButton(QIcon(":/icons/filter-light.svg"), "", mainFrame);
            filterBtn->setToolTip("Filter");
            connect(filterBtn, &QPushButton::clicked,
                        this, &GalleryWindow::openFilter);

            viewChangeBtn = new QPushButton(QIcon(":/icons/view-light.svg"), "", mainFrame);
            viewChangeBtn->setToolTip("Change View");
            connect(viewChangeBtn, &QPushButton::clicked,
                        this, &GalleryWindow::openViewChange);

            QFrame *vline2 = new QFrame(topBarFrame);
            vline2->setFrameStyle(QFrame::VLine | QFrame::Sunken);

            settingsBtn = new QPushButton(QIcon(":icons/settings-light.svg"), "", mainFrame);
            settingsBtn->setToolTip("Settings");
            connect(settingsBtn, &QPushButton::clicked,
                        this, &GalleryWindow::openSettings);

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

            foldersLstView = new QListView(galleryFrame);
            foldersLstView->setModel(model);
            foldersLstView->setItemDelegate(delegate);
            foldersLstView->setViewMode(QListView::IconMode);
            foldersLstView->setUniformItemSizes(true);
            foldersLstView->setResizeMode(QListView::Adjust);
            foldersLstView->setDragEnabled(false);
            foldersLstView->setEditTriggers(QListView::NoEditTriggers);
            foldersLstView->setMouseTracking(true);

            scrollbar = new AdaptiveScrollbar(this);
            foldersLstView->setVerticalScrollBar(scrollbar);
            scrollbar->readSettings();

            foldersLstView->installEventFilter(this);
            connect(foldersLstView, &QListView::entered,
                        delegate, [this](QModelIndex index){
                            delegate->cardEntered(QPersistentModelIndex(index));
                            this->showMessage(
                                index.data(Qt::UserRole).value<QFileInfo>().fileName() +
                                " - " +
                                QString::number(index.data(Qt::UserRole + 1).value<QFileInfoList>().size()) +
                                " items."
                            );
                        }
            );
            connect(foldersLstView, &QListView::clicked,
                        this, [this](const QModelIndex &index){
                            emit cardClicked(index);
                        }
            );
            connect(this, &GalleryWindow::leftCard,
                        delegate, &FolderCardDelegate::cardLeft);

            manager->initView(foldersLstView);
            manager->setMode(RenderManager::FOLDERS);
            connect(foldersLstView->verticalScrollBar(), &QScrollBar::valueChanged,
                        manager, &RenderManager::startRenderTimer);
            connect(delegate, &FolderCardDelegate::indexUpdated,
                        foldersLstView, [this](QPersistentModelIndex index){
                            if (index.isValid()) {
                                foldersLstView->update(QModelIndex(index));
                            }
                        }
            );

        galleryLayout->addWidget(foldersLstView, 1);

    mainLayout->addWidget(topBarFrame, 0);
    mainLayout->addWidget(galleryFrame, 1);

    setCentralWidget(mainFrame);
    statusBar()->showMessage("No directory selected.");

    filterDialog = new FilterDialog(this);
    connect(filterDialog, &FilterDialog::sortByName,
                this, &GalleryWindow::startSortByName);
    connect(filterDialog, &FilterDialog::sortByDate,
                this, &GalleryWindow::startSortByDate);
    connect(filterDialog, &FilterDialog::filterByName,
                this, &GalleryWindow::startFilterByName);

    nameFilterTimer = new QTimer(this);
    nameFilterTimer->setSingleShot(true);
    connect(nameFilterTimer, &QTimer::timeout,
                this, [this](){
                    manager->startRenderTimer();
                }
    );

    if (settings.value("maximize").toBool()) showMaximized();
    settings.endGroup();
}

bool GalleryWindow::eventFilter(QObject *watched, QEvent *event) {

    if (watched == foldersLstView) {

        if (event->type() == QEvent::Leave) {
            QMetaObject::invokeMethod(this, [this](){
                emit leftCard();
            }, Qt::QueuedConnection);
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

void GalleryWindow::initProxy() {

    proxy->setSourceModel(model);
    proxy->setDynamicSortFilter(true);
    proxy->setFilterCaseSensitivity(Qt::CaseInsensitive);
    proxy->setFilterRole(Qt::UserRole + 2);
    proxy->setFilterKeyColumn(0);
    foldersLstView->setModel(proxy);
}

bool GalleryWindow::isModelEmpty() {

    return model->rowCount() == 0 ? true : false;
}

void GalleryWindow::resetModels() {

    proxy->setSourceModel(nullptr);
    proxy->setFilterRole(Qt::DisplayRole);
    proxy->setSortRole(Qt::DisplayRole);
    foldersLstView->setModel(model);
}

void GalleryWindow::searchDir() {

    FolderProcessor *processor = new FolderProcessor();

    connect(processor, &FolderProcessor::dirProcessDone,
                this, &GalleryWindow::initModelDataAsync);
    connect(processor, &FolderProcessor::canDelete,
                processor, &FolderProcessor::deleteLater);
    connect(processor, &FolderProcessor::success,
                this, &GalleryWindow::showMessage);
    connect(processor, &FolderProcessor::failure,
                this, &GalleryWindow::showMessage);

    processor->processDirAsync(currentDirLnEdt->text());
}

void GalleryWindow::showMessage(const QString msg) {

    statusBar()->showMessage(msg);
}

void GalleryWindow::browseFolder() {

    QString selectedDir = QFileDialog::getExistingDirectory(this, "Choose Folder",
        currentDirLnEdt->text().isEmpty() ? QDir::rootPath() : currentDirLnEdt->text(),
        QFileDialog::ShowDirsOnly);

    if (!selectedDir.isEmpty()) {
        currentDirLnEdt->setText(selectedDir);
    }
}

void GalleryWindow::openSettings() {

    SettingsDialog *dialog = new SettingsDialog(this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);

    connect(dialog, &SettingsDialog::success,
                this, &GalleryWindow::showMessage);
    connect(dialog, &SettingsDialog::settingsChanged,
                delegate, &FolderCardDelegate::readSettings);
    connect(dialog, &SettingsDialog::settingsChanged,
                scrollbar, &AdaptiveScrollbar::readSettings);

    dialog->exec();
}

void GalleryWindow::initModelDataAsync(
    const QMap<QString, FolderProcessor::folderMetadata> folderNamesToMetadata) {

    if (!model) {
        qDebug() << "Model not initiated?";
        return;
    }

    resetModels();

    QThreadPool::globalInstance()->start([this, folderNamesToMetadata](){

        model->clear();

        for (QString folderName : folderNamesToMetadata.keys()) {

            QStandardItem *item = new QStandardItem();
            item->setData(
                QVariant::fromValue(folderNamesToMetadata.value(folderName).folderMeta), Qt::UserRole
            );
            item->setData(
                QVariant::fromValue(folderNamesToMetadata.value(folderName).filesMeta), Qt::UserRole + 1
            );
            item->setData(
                QVariant::fromValue(folderNamesToMetadata.value(folderName).folderMeta.fileName()), Qt::UserRole + 2
            );
            item->setData(
                QVariant::fromValue(folderNamesToMetadata.value(folderName).folderMeta.birthTime()), Qt::UserRole + 3
            );

            model->appendRow(item);
        }
        emit modelDataModified();
    }, Qt::QueuedConnection);
}

void GalleryWindow::openViewChange() {

    ViewChangeDialog *dialog = new ViewChangeDialog(this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);

    connect(dialog, &ViewChangeDialog::success,
                this, &GalleryWindow::showMessage);
    connect(dialog, &ViewChangeDialog::settingsChanged,
                delegate, &FolderCardDelegate::readSettings);
    connect(dialog, &ViewChangeDialog::settingsChanged,
                scrollbar, &AdaptiveScrollbar::readSettings);

    dialog->exec();
}

void GalleryWindow::openFilter() {

    filterDialog->show();

    QPointF point = filterBtn->mapToGlobal(QPoint(filterBtn->width() / 2, filterBtn->height()));
    point.setX(point.x() - filterDialog->width() / 2);
    point.setY(point.y() + 10);

    filterDialog->move(point.toPoint());
}

void GalleryWindow::startSortByName(bool nameAscend) {

    if (isModelEmpty()) return;

    qDebug() << "Name sort" << nameAscend;
    proxy->setSortRole(Qt::UserRole + 2);
    nameAscend ? proxy->sort(0, Qt::AscendingOrder) : proxy->sort(0, Qt::DescendingOrder);

    manager->startRenderTimer();
}

void GalleryWindow::startSortByDate(bool dateAscend) {

    if (isModelEmpty()) return;

    qDebug() << "Date sort" << dateAscend;
    proxy->setSortRole(Qt::UserRole + 3);
    dateAscend ? proxy->sort(0, Qt::AscendingOrder) : proxy->sort(0, Qt::DescendingOrder);

    manager->startRenderTimer();
}

void GalleryWindow::startFilterByName(QString name) {

    if (isModelEmpty()) return;

    qDebug() << "Name filter" << name;
    proxy->setFilterFixedString(name);
    nameFilterTimer->start(500);
}

void GalleryWindow::resizeEvent(QResizeEvent *event) {

    QMainWindow::resizeEvent(event);

    QSettings settings;
    settings.beginGroup("galleryWindow");
    settings.setValue("width", event->size().width());
    settings.setValue("height", event->size().height());
    settings.endGroup();

    manager->startRenderTimer();
}

void GalleryWindow::closeEvent(QCloseEvent *event) {

    QMainWindow::closeEvent(event);

    QSettings settings;
    if (settings.value("settings/saveDirCheck").toBool()){
        settings.setValue("galleryWindow/lastDir", currentDirLnEdt->text());
    }
    else {
        settings.remove("galleryWindow/lastDir");
    }

    manager->startRenderTimer();
}

void GalleryWindow::changeEvent(QEvent *event) {

    QMainWindow::changeEvent(event);

    if (event->type() == QEvent::WindowStateChange) {

        QSettings settings;
        settings.beginGroup("galleryWindow");

        if (isMaximized()) {
            settings.setValue("maximize", true);
        }
        else {
            settings.remove("maximize");
        }
        settings.endGroup();
    }
}






