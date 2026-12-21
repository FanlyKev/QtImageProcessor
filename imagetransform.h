#ifndef IMAGETRANSFORM_H
#define IMAGETRANSFORM_H

// Part 1：幾何轉換視窗（左邊控制項、右邊預覽）
#include <QWidget>
#include <QImage>
#include <QString>

class QHBoxLayout;
class QVBoxLayout;
class QGroupBox;
class QCheckBox;
class QPushButton;
class QDial;
class QLabel;

class ImageTransform : public QWidget
{
    Q_OBJECT

public:
    explicit ImageTransform(QWidget *parent = nullptr);
    ~ImageTransform();

    // Part 2：主視窗用這個函式把目前的影像交給轉換視窗
    void setImage(const QImage &image, const QString &sourcePath = QString());

signals:
    void imageApplied(const QImage &image);   // 按「套用」時，把結果交回主視窗

private slots:
    void mirroredImage();   // 鏡射（按「執行」）
    void rotatedImage();    // 旋轉（轉動旋鈕）
    void applyImage();      // 套用轉換結果到主視窗
    void saveImage();       // 另存轉換結果

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void updatePreview();   // 把 dstImg 顯示在預覽區

    // 版面
    QHBoxLayout *mainLayout;
    QVBoxLayout *leftLayout;
    QGroupBox   *mirrorGroup;
    QVBoxLayout *groupLayout;

    // 控制項
    QCheckBox   *hCheckBox;
    QCheckBox   *vCheckBox;
    QPushButton *mirrorButton;
    QDial       *rotateDial;
    QLabel      *angleLabel;
    QPushButton *applyButton;
    QPushButton *saveButton;

    // 預覽區
    QLabel      *inWin;

    // 影像資料
    QImage  srcImg;       // 旋轉的基準（開啟時的影像，鏡射後會更新）
    QImage  dstImg;       // 目前的轉換結果（預覽與另存都用它）
    QString srcPath;      // 原檔路徑，用來避免蓋掉原圖
};

#endif // IMAGETRANSFORM_H
