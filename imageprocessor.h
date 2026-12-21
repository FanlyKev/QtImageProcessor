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

private slots:
    // 宣告 Qt 類別槽函數（PDF p.9）
    void showOpenFile();
    // 練習：放大、縮小（PDF p.24-25）
    void zoomIn();
    void zoomOut();
    // Part 2：開啟幾何轉換視窗
    void showGeometryTransform();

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

    // 練習：工具功能表、工具列與動作物件（PDF p.24-25）
    QMenu    *toolMenu;
    QToolBar *toolTool;
    QAction  *zoomInAction;
    QAction  *zoomOutAction;
    void showResult(const QImage &result);

    // Part 2：幾何轉換（選單與工具列共用同一個 QAction）
    QAction        *geometryAction;
    ImageTransform *gWin;          // 只建立一次，重複使用

protected:
    void closeEvent(QCloseEvent *event) override;
};

#endif // IMAGEPROCESSOR_H
