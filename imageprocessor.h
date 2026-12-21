#ifndef IMAGEPROCESSOR_H
#define IMAGEPROCESSOR_H

// 引入所需之 Qt 類別標頭檔（PDF p.8）
#include <QMainWindow>
#include <QAction>
#include <QMenu>
#include <QToolBar>
#include <QImage>
#include <QLabel>
#include "imagetransform.h"
const int hisSize = 256;   // 直方圖：256 個灰階
const int H = hisSize;
const int W = hisSize;

class ImageProcessor : public QMainWindow
{
    Q_OBJECT

public:
    ImageProcessor(QWidget *parent = 0);
    ~ImageProcessor();
    // 宣告 Qt 類別成員函數（PDF p.9）
    void createActions();
    void createMenus();
    void createToolBars();
    void loadFile(QString filename);
    void calcHist(QImage *srcImg, unsigned int *hisMtx);        // 計算直方圖
    void drawHistogram(unsigned int *hisMtx, QImage *rsltImg);  // 繪製直方圖

private slots:
    // 宣告 Qt 類別槽函數（PDF p.9）
    void showOpenFile();
    // 儲存、另存新檔
    void saveFile();
    void saveFileAs();
    // 練習：放大、縮小（PDF p.24-25）
    void zoomIn();
    void zoomOut();
    // Part 2：開啟幾何轉換視窗
    void showGeometryTransform();
    void showHistogram();          // 直方圖槽函數
    // 接收轉換視窗「套用」的結果
    void applyTransform(const QImage &image);

private:
    // 宣告 Qt 類別成員變數（PDF p.10）
    QWidget  *central;
    QMenu    *fileMenu;
    QToolBar *fileTool;
    QImage    img;
    QString   filename;
    QLabel   *imgWin;
    QAction  *openFileAction;
    QAction  *exitAction;

    // 儲存、另存新檔（是否有未儲存的變更由 isWindowModified() 記錄）
    QAction  *saveAction;
    QAction  *saveAsAction;
    bool      overwriteConfirmed = false;   // 使用者是否已同意覆蓋目前的檔案
    bool      writeImage(const QString &path);
    void      setCurrentFile(const QString &path);

    // 練習：工具功能表、工具列與動作物件（PDF p.24-25）
    QMenu    *toolMenu;
    QToolBar *toolTool;
    QAction  *zoomInAction;
    QAction  *zoomOutAction;
    void showResult(const QImage &result);

    // Part 2：幾何轉換（選單與工具列共用同一個 QAction）
    QAction        *geometryAction;
    ImageTransform *gWin;          // 只建立一次，重複使用
    // 直方圖
    QAction *histogramAction;
    QLabel  *dstWin;
    QImage   dstImg;
    unsigned int mtx[hisSize];

protected:
    void closeEvent(QCloseEvent *event) override;
};

#endif // IMAGEPROCESSOR_H
