#pragma once
#include "HDBase/DQueue.hpp"
#include "HDMemory/DSharedPointer.hpp"
#include "hook.h"
#include <QSet>
#include <QWidget>
#include "ui_OneGrab.h"
#include <windows.h>

class AIHandler;
class BtnBar;
class QRCodeBar;
class DProgressBox;
class DUpdateHandler;
class LabelIsland1;
class LabelIsland2;
class LabelIsland3;
class LabelIsland4;
class LabelIsland5;
class MouseWindow;
namespace cv
{
	class Mat;
};

using LabelIsland = LabelIsland1;


class OneGrab : public QWidget
{
    Q_OBJECT

public:
    OneGrab(QWidget *parent = Q_NULLPTR);
	~OneGrab();
	void doGrab();
	void checkUpdate(bool showDialogOnLatest = false);

signals:
	void sigFixedImageDownloadFinished(QPixmap pixmap);

public slots:
	void slotKeyPressed(const KeyInfo& info);

private slots:
	void slotTranslate();
	void slotFixed(bool showAI);
	void slotFixedOldOne();
	void slotFixedCopyOne();
	void slotFixedImageDownloadFinished(QPixmap pixmap);  // 其实这个函数就是把图片做成LabelIsland
	void slotSave();
	void slotCopy();
	void slotSelectionChanged(const QRectF& rect);
	void slotRefreshPixelInfo(const QPoint& mousePos);
	void slotMouseEventInWindow(QMouseEvent* event);
	void slotPosChanged(const QPoint& pos);
	void slotNewVersionAvailable(const QString& version, const QString& url
		, const QString& notes, const QString& download);
	// 后台线程检查更新器结束后回到主线程执行，之后再检查主程序更新
	void slotCheckNewUpdaterFinished();

private:
	// 获取所有显示器组成的一张图片
	DSharedPointer<QPixmap> getFullPixmap(QRect& screenRect);

	// 对图像做防隐水印处理
	void doFSY(cv::Mat& mat);

	// 执行自动二维码识别
	void doAutoQRCode();

	// 根据选区矩形(已转换为本窗口坐标)摆放二维码条
	void updateQRCodeBarPos(const QRect& selectionRect);

	QColor getPixelColor(const QPoint& pos);
	void finishGrab();

	// 异步下载网络图片
	void DownloadImage(const QString& url);

	// 保存图片到缓冲区，返回图片的绝对路径
	QString save2Buffer(const QString& timestamp, const QPixmap& pixmap);

	// 获取所有LabelIsland的rect，onlyShowing控制是否只返回正在显示的
	DList<QRect> getLabelIslandRects(bool onlyShowing);

	void fixedLabelIsland(const QPixmap& croppedPixmap, const QRect& croppedRect, bool showAI);

	// 翻译：AIOCR 开关决定直接把图片发模型，还是先本地 OCR 再让模型翻译
	void translateByAI(const QPixmap& croppedPixmap, const QRect& croppedRect);
	void translateByWindowsOcr(const QPixmap& croppedPixmap, const QRect& croppedRect);

	// 检查更新器是否有新版本，有就下载更新
	void checkNewUpdater();

	void resizeEvent(QResizeEvent* event) override;
	//void mousePressEvent(QMouseEvent* event) override;
	//void mouseMoveEvent(QMouseEvent* event) override;
	//void mouseReleaseEvent(QMouseEvent* event) override;

    Ui::OneGrabClass ui;
	BtnBar* btnBar_;
	QRCodeBar* qrCodeBar_;
	MouseWindow* mouseWindow_;
	DSharedPointer<QPixmap> fullPixmap_;
	bool ignoreKeyPress_;  // 忽略键盘按键
	DQueue<LabelIsland*> islandBuffer_;
	DUpdateHandler* updateHelper_;
	DProgressBox* progressBox_;
	bool showLatestDialog_ = false;
};
