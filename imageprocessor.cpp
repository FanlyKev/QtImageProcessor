#include "imageprocessor.h"
// 引入所需之 Qt 類別標頭檔（PDF p.13）
#include <QHBoxLayout>
#include <QMenuBar>
#include <QFileDialog>
#include <QDebug>
#include <QMessageBox>
#include <QStatusBar>
#include <QCloseEvent>
#include <QPainter>
#include <cstring>
#include <QFileInfo>
#include <QPainter>
#include <QSaveFile>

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
    dstWin = new QLabel(this);             // 直方圖顯示視窗
    dstWin->setWindowFlag(Qt::Window);
    dstWin->setWindowTitle(QStringLiteral("直方圖"));
    dstWin->resize(300, 200);
    dstWin->setScaledContents(true);
    connect(gWin, &ImageTransform::imageApplied, this, &ImageProcessor::applyTransform);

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

    // 儲存、另存新檔：開啟影像後才能使用
    saveAction = new QAction(QStringLiteral("儲存&S"), this);
    saveAction->setShortcut(tr("Ctrl+S"));
    saveAction->setStatusTip(QStringLiteral("儲存影像到目前的檔案"));
    saveAction->setEnabled(false);
    connect(saveAction, &QAction::triggered, this, &ImageProcessor::saveFile);

    saveAsAction = new QAction(QStringLiteral("另存新檔&A"), this);
    saveAsAction->setShortcut(tr("Ctrl+Shift+S"));
    saveAsAction->setStatusTip(QStringLiteral("將影像存成另一個檔案"));
    saveAsAction->setEnabled(false);
    connect(saveAsAction, &QAction::triggered, this, &ImageProcessor::saveFileAs);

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

    histogramAction = new QAction(QStringLiteral("直方圖"), this);
    histogramAction->setShortcut(tr("Ctrl+H"));
    histogramAction->setStatusTip(QStringLiteral("影像直方圖"));
    histogramAction->setEnabled(false);    // 沒開圖之前不能按
    connect(histogramAction, &QAction::triggered, this, &ImageProcessor::showHistogram);
}

// 函數程式碼：建立功能表（PDF p.17）
void ImageProcessor::createMenus()
{
    fileMenu = menuBar()->addMenu(QStringLiteral("檔案&F"));
    fileMenu->addAction(openFileAction);
    fileMenu->addAction(saveAction);
    fileMenu->addAction(saveAsAction);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAction);

    // ---- 練習（PDF p.24）：工具功能表 ----
    toolMenu = menuBar()->addMenu(QStringLiteral("工具&T"));
    toolMenu->addAction(zoomInAction);
    toolMenu->addAction(zoomOutAction);
    toolMenu->addAction(geometryAction);   // Part 2：選單入口
    toolMenu->addAction(histogramAction);
}

// 函數程式碼：建立檔案工具列（PDF p.22）
void ImageProcessor::createToolBars()
{
    fileTool = addToolBar("file");
    fileTool->addAction(openFileAction);
    fileTool->addAction(saveAction);

    // ---- 練習（PDF p.24）：工具工具列 ----
    toolTool = addToolBar("tool");
    toolTool->addAction(zoomInAction);
    toolTool->addAction(zoomOutAction);
    toolTool->addAction(geometryAction);   // Part 2：工具列入口（同一個 QAction）
    toolTool->addAction(histogramAction);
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
    histogramAction->setEnabled(true);            // 有圖了，直方圖可以按
    imgWin->setPixmap(QPixmap::fromImage(img));   // 顯示在視窗中心元件
    statusBar()->showMessage(QStringLiteral("%1  (%2 x %3)")
                             .arg(filename).arg(img.width()).arg(img.height()));

    setCurrentFile(filename);
    overwriteConfirmed = false;                   // 新開的檔案，第一次覆蓋前要再確認
    saveAction->setEnabled(true);
    saveAsAction->setEnabled(true);

    // 轉換視窗還開著就換成新影像，避免把舊影像「套用」到新檔案上
    if (gWin->isVisible())
        gWin->setImage(img, filename);
}

// 記錄目前的檔案並更新標題；此時影像與檔案內容一致，所以清除「已修改」標記
void ImageProcessor::setCurrentFile(const QString &path)
{
    filename = path;
    setWindowTitle(QFileInfo(path).fileName() + QStringLiteral("[*] - 影像處理"));
    setWindowModified(false);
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

    loadFile(name);                               // 讀取成功才會更新 filename
}

// 儲存（Ctrl+S）：寫回目前的檔案，第一次覆蓋前先確認
void ImageProcessor::saveFile()
{
    if (img.isNull())
        return;

    if (!isWindowModified()) {                    // 沒有變更就不重寫，避免 JPEG 重複壓縮
        statusBar()->showMessage(QStringLiteral("沒有變更"));
        return;
    }

    if (!overwriteConfirmed) {
        QMessageBox::StandardButton answer = QMessageBox::question(
            this, QStringLiteral("儲存"),
            QStringLiteral("要覆蓋原始圖片嗎？\n%1").arg(filename),
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
        if (answer != QMessageBox::Yes)
            return;
    }

    writeImage(filename);
}

// 另存新檔（Ctrl+Shift+S）：檔案已存在時，由對話盒詢問是否取代
void ImageProcessor::saveFileAs()
{
    if (img.isNull())
        return;

    QFileInfo fi(filename);
    QString defaultName = fi.absolutePath() + "/" + fi.completeBaseName() + "_new.png";
    QString path = QFileDialog::getSaveFileName(this, QStringLiteral("另存新檔"), defaultName,
                                                "PNG (*.png);;JPEG (*.jpg *.jpeg);;BMP (*.bmp)");
    if (path.isEmpty())                           // 使用者按取消
        return;

    writeImage(path);
}

// 把 img 寫入檔案；成功後 path 成為目前的檔案，失敗則保留原檔與「已修改」標記
bool ImageProcessor::writeImage(const QString &path)
{
    const QString suffix = QFileInfo(path).suffix().toLower();
    const bool isJpeg = (suffix == "jpg" || suffix == "jpeg");
    if (!isJpeg && suffix != "png" && suffix != "bmp") {
        QMessageBox::warning(this, QStringLiteral("存檔失敗"),
                             QStringLiteral("不支援的檔案格式，請使用 png、jpg、jpeg 或 bmp：\n%1").arg(path));
        return false;
    }

    // JPEG、BMP 不保留透明度：先鋪白底，旋轉後的空白角落才不會變黑
    QImage out = img;
    if (suffix != "png" && img.hasAlphaChannel()) {
        out = QImage(img.size(), QImage::Format_RGB32);
        out.fill(Qt::white);
        QPainter painter(&out);
        painter.drawImage(out.rect(), img);
    }

    // QSaveFile 先寫暫存檔，commit() 成功才取代原檔，寫入失敗不會弄壞原圖
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly)
        || !out.save(&file, suffix.toLatin1().constData(), isJpeg ? 95 : -1)
        || !file.commit()) {
        QMessageBox::warning(this, QStringLiteral("存檔失敗"),
                             QStringLiteral("無法寫入檔案：\n%1").arg(path));
        return false;
    }

    setCurrentFile(path);
    overwriteConfirmed = true;
    statusBar()->showMessage(QStringLiteral("已儲存：%1").arg(path));
    return true;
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

// 轉換視窗按「套用」：更新主視窗的影像，並標記為尚未儲存
void ImageProcessor::applyTransform(const QImage &image)
{
    img = image;
    imgWin->setPixmap(QPixmap::fromImage(img));
    setWindowModified(true);
    statusBar()->showMessage(QStringLiteral("已套用幾何轉換  (%1 x %2)")
                             .arg(img.width()).arg(img.height()));
}

// 關閉主視窗時，一起關掉轉換視窗
void ImageProcessor::closeEvent(QCloseEvent *event)
{
    gWin->close();
    dstWin->close();
    QMainWindow::closeEvent(event);
}

// ---- 直方圖顯示槽函數 ----
void ImageProcessor::showHistogram()
{
    if (img.isNull())
        return;
    calcHist(&img, mtx);
    drawHistogram(mtx, &dstImg);
    dstWin->setPixmap(QPixmap::fromImage(dstImg));

    // 讀數：總和與非零的 bin
    unsigned int sum = 0;
    QString text;
    for (int i = 0; i < hisSize; i++) {
        sum += mtx[i];
        if (mtx[i] > 0)
            text += QString("  H[%1]=%2").arg(i).arg(mtx[i]);
    }
    statusBar()->showMessage(QStringLiteral("直方圖 總和 %1 ").arg(sum) + text);

    dstWin->show();
    dstWin->raise();
}

// ---- 計算直方圖 ----
void ImageProcessor::calcHist(QImage *srcImg, unsigned int *hisMtx)
{
    int i, j;
    int tmpPix;

    memset((void *) hisMtx, 0, sizeof(unsigned int) * hisSize);   // 每次先歸零
    for (j = 0; j < srcImg->height(); j++)
        for (i = 0; i < srcImg->width(); i++)
        {
            tmpPix = qGray(srcImg->pixel(i, j));   // 轉成 0~255 的灰階
            hisMtx[tmpPix]++;                      // 那一格加 1
        }
}

// ---- 繪製直方圖 ----
void ImageProcessor::drawHistogram(unsigned int *hisMtx, QImage *rsltImg)
{
    int i;
    unsigned int max = 0;
    int top;
    *rsltImg = QImage(QSize(W, H), QImage::Format_RGB32);
    rsltImg->fill(Qt::white);
    for (max = 0, i = 0; i < hisSize; i++)
        if (hisMtx[i] > max) max = hisMtx[i];
    if (max == 0)                          // 沒有像素就不畫
        return;

    QPainter painter;
    painter.begin(rsltImg);
    painter.setPen(Qt::black);
    for (i = 0; i < hisSize; i++)
    {
        if (hisMtx[i] == 0)
            continue;                      // 空的 bin 不畫
        top = H - (hisMtx[i] * H) / max;   // 次數越多，top 越上面
        painter.drawLine(i, top, i, H - 1);
    }
    painter.end();
}