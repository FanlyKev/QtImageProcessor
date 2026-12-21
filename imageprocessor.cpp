#include "imageprocessor.h"
// 引入所需之 Qt 類別標頭檔（PDF p.13）
#include <QHBoxLayout>
#include <QMenuBar>
#include <QFileDialog>
#include <QDebug>
#include <QMessageBox>
#include <QStatusBar>
#include <QCloseEvent>

// 建構函數程式碼（PDF p.14）
ImageProcessor::ImageProcessor(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("影像處理"));
    central = new QWidget();
    QHBoxLayout *mainLayout = new QHBoxLayout(central);
    imgWin = new QLabel();
    QPixmap *initPixmap = new QPixmap(300, 200);
    initPixmap->fill(QColor(255, 255, 255));
    imgWin->resize(300, 200);
    imgWin->setScaledContents(true);
    imgWin->setPixmap(*initPixmap);
    mainLayout->addWidget(imgWin);
    setCentralWidget(central);
    gWin = new ImageTransform(this);       // Part 2：主視窗持有轉換視窗
    gWin->setWindowFlag(Qt::Window);       // 以獨立視窗顯示

    createActions();
    createMenus();
    createToolBars();
}

ImageProcessor::~ImageProcessor()
{
}

// 函數程式碼：建立動作物件（PDF p.16）
void ImageProcessor::createActions()
{
    openFileAction = new QAction(QStringLiteral("開啓檔案&O"), this);
    openFileAction->setShortcut(tr("Ctrl+O"));
    openFileAction->setStatusTip(QStringLiteral("開啓影像檔案"));
    connect(openFileAction, &QAction::triggered, this, &ImageProcessor::showOpenFile);

    exitAction = new QAction(QStringLiteral("結束&Q"), this);
    exitAction->setShortcut(tr("Ctrl+Q"));
    exitAction->setStatusTip(QStringLiteral("退出程式"));
    connect(exitAction, &QAction::triggered, this, &ImageProcessor::close);

    // ---- 練習（PDF p.24-25）：放大、縮小 ----
    zoomInAction = new QAction(QStringLiteral("放大"), this);
    zoomInAction->setStatusTip(QStringLiteral("放大影像"));
    connect(zoomInAction, &QAction::triggered, this, &ImageProcessor::zoomIn);

    zoomOutAction = new QAction(QStringLiteral("縮小"), this);
    zoomOutAction->setStatusTip(QStringLiteral("縮小影像"));
    connect(zoomOutAction, &QAction::triggered, this, &ImageProcessor::zoomOut);

    // ---- Part 2：幾何轉換 ----
    geometryAction = new QAction(QStringLiteral("幾何轉換&G"), this);
    geometryAction->setShortcut(tr("Ctrl+G"));
    geometryAction->setStatusTip(QStringLiteral("影像幾何轉換"));
    connect(geometryAction, &QAction::triggered, this, &ImageProcessor::showGeometryTransform);
}

// 函數程式碼：建立功能表（PDF p.17）
void ImageProcessor::createMenus()
{
    fileMenu = menuBar()->addMenu(QStringLiteral("檔案&F"));
    fileMenu->addAction(openFileAction);
    fileMenu->addAction(exitAction);

    // ---- 練習（PDF p.24）：工具功能表 ----
    toolMenu = menuBar()->addMenu(QStringLiteral("工具&T"));
    toolMenu->addAction(zoomInAction);
    toolMenu->addAction(zoomOutAction);
    toolMenu->addAction(geometryAction);   // Part 2：選單入口
}

// 函數程式碼：建立檔案工具列（PDF p.22）
void ImageProcessor::createToolBars()
{
    fileTool = addToolBar("file");
    fileTool->addAction(openFileAction);

    // ---- 練習（PDF p.24）：工具工具列 ----
    toolTool = addToolBar("tool");
    toolTool->addAction(zoomInAction);
    toolTool->addAction(zoomOutAction);
    toolTool->addAction(geometryAction);   // Part 2：工具列入口（同一個 QAction）
}

// 函數程式碼：載入影像檔並顯示於視窗中心元件上（PDF p.19）
// 修正：先用暫時的 QImage 讀取，成功才換掉原本的影像；失敗就跳出錯誤訊息（F05、T04）
void ImageProcessor::loadFile(QString filename)
{
    qDebug() << QString("file name:%1").arg(filename);

    QImage newImg;
    if (!newImg.load(filename)) {
        QMessageBox::warning(this, QStringLiteral("錯誤"),
                             QStringLiteral("無法開啓影像檔：\n%1").arg(filename));
        return;                                   // 保留原本的影像，不會變空白
    }

    img = newImg;                                 // 讀取成功才更新
    imgWin->setPixmap(QPixmap::fromImage(img));   // 顯示在視窗中心元件
    statusBar()->showMessage(QStringLiteral("%1  (%2 x %3)")
                             .arg(filename).arg(img.width()).arg(img.height()));
}

// 函數程式碼：啟動檔案對話盒，供使用者挑選檔案路徑與檔名後，
// 呼叫載入影像檔並顯示於視窗中心元件上（PDF p.20）
// 修正：第二張影像直接更新目前視窗（T06），按取消則什麼都不做（F05、T03）
void ImageProcessor::showOpenFile()
{
    QString name = QFileDialog::getOpenFileName(this,
                                                QStringLiteral("開啓影像"),
                                                tr("."),
                                                "Images (*.png *.jpg *.jpeg *.bmp)"
                                                ";;bmp(*.bmp);;png(*.png);;Jpeg(*.jpg *.jpeg)");
    if (name.isEmpty())                           // 使用者按取消
        return;

    filename = name;
    loadFile(filename);
}

// ---- 練習（PDF p.25）：處理結果顯示在新視窗 ----
void ImageProcessor::showResult(const QImage &result)
{
    QLabel *resultWin = new QLabel();
    resultWin->setAttribute(Qt::WA_DeleteOnClose);
    resultWin->setWindowTitle(QStringLiteral("處理結果"));
    resultWin->setPixmap(QPixmap::fromImage(result));
    resultWin->resize(result.size());
    resultWin->show();
}

void ImageProcessor::zoomIn()
{
    if (img.isNull())
        return;
    showResult(img.scaled(img.width() * 2, img.height() * 2,
                          Qt::KeepAspectRatio, Qt::SmoothTransformation));
}

void ImageProcessor::zoomOut()
{
    if (img.isNull())
        return;
    showResult(img.scaled(img.width() / 2, img.height() / 2,
                          Qt::KeepAspectRatio, Qt::SmoothTransformation));
}

// ---- Part 2：把目前的影像傳給幾何轉換視窗 ----
void ImageProcessor::showGeometryTransform()
{
    if (img.isNull()) {                    // 還沒開圖
        QMessageBox::information(this, QStringLiteral("幾何轉換"),
                                 QStringLiteral("請先開啟影像"));
        return;
    }
    gWin->setImage(img, filename);         // 每次都傳入最新的影像，不會顯示舊圖
    gWin->show();
    gWin->raise();
    gWin->activateWindow();
}

// 關閉主視窗時，一起關掉轉換視窗
void ImageProcessor::closeEvent(QCloseEvent *event)
{
    gWin->close();
    QMainWindow::closeEvent(event);
}
