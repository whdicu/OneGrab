#pragma once
#pragma execution_character_set("utf-8")
#include "HDBase/DList.hpp"
#include <QMenu>


namespace alibabacloud::oss2
{
	class OSSClient;
}


class OSSHandler : QObject
{
	Q_OBJECT

public:
	OSSHandler(const QString& keyId, const QString& keySecret, QWidget* parent = nullptr);
	~OSSHandler();

	QImage getImage(const QString& bucket, const QString& key);
	QString getFileText(const QString& bucket, const QString& key);

private:
	alibabacloud::oss2::OSSClient* ossClient_;
};
