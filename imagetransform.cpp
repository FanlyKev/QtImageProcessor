#include "imagetransform.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGroupBox>
#include <QCheckBox>
#include <QPushButton>
#include <QDial>
#include <QLabel>
#include <QSpacerItem>
#include <QPixmap>
#include <QTransform>
#include <QFileDialog>
#include <QFileInfo>
#include <QMessageBox>
#include <QResizeEvent>

// ---------- Part 1：建立轉換介面（左控制、右預覽） ----------
ImageTransform::ImageTransform(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle(QStringLiteral("幾何轉換"));

    mainLayout  = new QHBoxLayout(this);
    leftLayout  = new QVBoxLayout();
    mirrorGroup = new QGroupBox(QStringLiteral("鏡射"), this);
    groupLayout = new QVBoxLayout(mirrorGroup);

    hCheckBox    = new QCheckBox(QStringLiteral("水平"), mirrorGroup);
    vCheckBox    = new QCheckBox(QStringLiteral("垂直"), mirrorGroup);
    mirrorButton = new QPushButton(QStringLiteral("執行"), mirrorGroup);
    groupLayout->addWidget(hCheckBox);
    groupLayout->addWidget(vCheckBox);
    groupLayout->addWidget(mirrorButton);
    leftLayout->addWidget(mirrorGroup);

    applyButton = new QPushButton(QStringLiteral("套用"), this);
    leftLayout->addWidget(applyButton);

    saveButton = new QPushButton(QStringLiteral("存檔"), this);
    leftLayout->addWidget(saveButton);

    rotateDial = new QDial(this);
    rotateDial->setRange(0, 359);        // 旋鈕代表 0~359 度
    rotateDial->setWrapping(true);
    rotateDial->setNotchesVisible(true);
    leftLayout->addWidget(rotateDial);

    angleLabel = new QLabel(QStringLiteral("旋轉 0°"), this);
    angleLabel->setAlignment(Qt::AlignCenter);
    leftLayout->addWidget(angleLabel);

    leftLayout->addItem(new QSpacerItem(20, 40, QSizePolicy::Minimum,
                                        QSizePolicy::Expanding));
    mainLayout->addLayout(leftLayout);

    inWin = new QLabel(this);
    inWin->setMinimumSize(360, 300);
    inWin->setAlignment(Qt::AlignCenter);
    inWin->setStyleSheet("background-color: white;");
    mainLayout->addWidget(inWin, 1);

    // typed connect：控制項事件 → 槽函數
    connect(mirrorButton, &QPushButton::clicked, this, &ImageTransform::mirroredImage);
    connect(rotateDial, &QDial::valueChanged, this, &ImageTransform::rotatedImage);
    connect(applyButton, &QPushButton::clicked, this, &ImageTransform::applyImage);
    connect(saveButton, &QPushButton::clicked, this, &ImageTransform::saveImage);
}

ImageTransform::~ImageTransform()
{
}

// ---------- Part 2：主視窗傳入目前的影像 ----------
void ImageTransform::setImage(const QImage &image, const QString &sourcePath)
{
    srcImg  = image;                 // 複製一份，主視窗的 img 不會被改到
    dstImg  = image;
    srcPath = sourcePath;

    // 重開視窗時把控制項歸零，避免顯示上一次的結果
    hCheckBox->setChecked(false);
    vCheckBox->setChecked(false);
    rotateDial->blockSignals(true);
    rotateDial->setValue(0);
    rotateDial->blockSignals(false);
    angleLabel->setText(QStringLiteral("旋轉 0°"));

    updatePreview();
}

// ---------- 鏡射：讀兩個勾選框，對基準影像做水平／垂直／雙向鏡射 ----------
void ImageTransform::mirroredImage()
{
    if (srcImg.isNull())
        return;

    bool H = hCheckBox->isChecked();
    bool V = vCheckBox->isChecked();
    if (!H && !V)
        return;                      // 兩個都沒勾就不做事

#if QT_VERSION >= QT_VERSION_CHECK(6, 9, 0)
    Qt::Orientations dir;
    if (H) dir |= Qt::Horizontal;
    if (V) dir |= Qt::Vertical;
    srcImg = srcImg.flipped(dir);    // Qt 6.9 以後用 flipped()
#else
    srcImg = srcImg.mirrored(H, V);  // 舊版 Qt 用 mirrored()
#endif

    rotatedImage();                  // 用目前旋鈕的角度重新產生結果
}

// ---------- 旋轉：旋鈕的值是「相對基準」的角度，不會累加 ----------
void ImageTransform::rotatedImage()
{
    if (srcImg.isNull())
        return;

    int angle = rotateDial->value();
    QTransform tran;
    tran.rotate(angle);
    dstImg = srcImg.transformed(tran);   // 每次都從 srcImg 轉，0→30→90 結果就是 90°

    angleLabel->setText(QStringLiteral("旋轉 %1°").arg(angle));
    updatePreview();
}

// ---------- 套用：把 dstImg 交給主視窗（重複按結果相同，不會累加） ----------
void ImageTransform::applyImage()
{
    if (dstImg.isNull())
        return;
    emit imageApplied(dstImg);
}

// ---------- 另存：存的是 dstImg（目前結果），處理取消與失敗 ----------
void ImageTransform::saveImage()
{
    if (dstImg.isNull()) {
        QMessageBox::information(this, QStringLiteral("存檔"),
                                 QStringLiteral("目前沒有影像可以儲存"));
        return;
    }

    // 預設檔名：原檔名後面加 _new，避免直接蓋掉原圖
    QString defaultName = "result.png";
    if (!srcPath.isEmpty()) {
        QFileInfo fi(srcPath);
        defaultName = fi.absolutePath() + "/" + fi.completeBaseName() + "_new.png";
    }

    QString path = QFileDialog::getSaveFileName(this, QStringLiteral("存檔"), defaultName,
                                                "PNG (*.png);;JPEG (*.jpg *.jpeg);;BMP (*.bmp)");
    if (path.isEmpty())              // 使用者按取消
        return;

    // 原圖保留：不允許存到原本的檔案
    if (!srcPath.isEmpty() &&
        QFileInfo(path).absoluteFilePath() == QFileInfo(srcPath).absoluteFilePath()) {
        QMessageBox::warning(this, QStringLiteral("存檔"),
                             QStringLiteral("不能覆蓋原始圖片，請換一個檔名"));
        return;
    }

    if (!dstImg.save(path)) {        // save() 回傳 false 代表寫入失敗
        QMessageBox::warning(this, QStringLiteral("存檔失敗"),
                             QStringLiteral("無法寫入檔案：\n%1").arg(path));
        return;
    }

    QMessageBox::information(this, QStringLiteral("存檔"),
                             QStringLiteral("已儲存：\n%1").arg(path));
}

// ---------- 預覽：縮放只影響顯示，dstImg 的像素不變 ----------
void ImageTransform::updatePreview()
{
    if (dstImg.isNull()) {
        inWin->clear();
        return;
    }
    QPixmap pix = QPixmap::fromImage(dstImg);
    inWin->setPixmap(pix.scaled(inWin->size(), Qt::KeepAspectRatio,
                                Qt::FastTransformation));
}

void ImageTransform::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    updatePreview();
}
