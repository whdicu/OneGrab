#include "OSSHandler.h"
#include "alibabacloud/oss2/ClientConfiguration.h"
#include "alibabacloud/oss2/OSSClient.h"
#include "alibabacloud/oss2/credentials/CredentialsProvider.h"
#include <QDebug>


namespace oss = alibabacloud::oss2;


OSSHandler::OSSHandler(const QString& keyId, const QString& keySecret, QWidget *parent)
	: QObject(parent)
{
	auto conf = oss::ClientConfiguration::loadDefault();
	conf.region = "cn-hangzhou";
	conf.credentialsProvider = std::make_shared<oss::AnonymousCredentialsProvider>();
	
	// 设置连接超时时间为 10 秒
	conf.connectTimeout = 10000;
	// 设置读写超时时间为 30 秒
	conf.readWriteTimeout = 30000;

	ossClient_ = new oss::OSSClient(conf);

	auto outcome = ossClient_->listBuckets(
		oss::models::ListBucketsRequest());

	if (outcome.has_value())
	{
		auto& result = outcome.value();
		for (auto& bucket : result.getBuckets()) {
			qDebug() << "OSSHandler init successed! Bucket: name:" << QString::fromStdString(bucket.name)
				<< ", region:" << QString::fromStdString(bucket.region)
				<< ", storageClass:" << QString::fromStdString(bucket.storageClass);
		}
	}
	else
	{
		auto& err = outcome.error();
		qDebug() << "OSSHandler init faild! Error Code: " << QString::fromStdString(err.getCode());
		qDebug() << "Error Message: " << QString::fromStdString(err.getMessage());
		qDebug() << "Request ID: " << QString::fromStdString(err.getRequestId());
	}
}

OSSHandler::~OSSHandler()
{
}

QImage OSSHandler::getImage(const QString& bucket, const QString& key)
{
	// 获取文件
	oss::GetObjectOutcome outcome = ossClient_->getObject(
		oss::models::GetObjectRequest()
		.setBucket(bucket.toStdString())
		.setKey(key.toStdString()));

	if (!outcome.has_value())
	{
		qWarning() << __FUNCTION__ << "faild!";
		return QImage();
	}
	
	auto& body = outcome->getBody();

	std::string imageData((std::istreambuf_iterator<char>(*body)),
		std::istreambuf_iterator<char>());

	QByteArray byteArray = QByteArray::fromStdString(imageData);
	QImage image = QImage::fromData(byteArray);
	return image;
}

QString OSSHandler::getFileText(const QString& bucket, const QString& key)
{
	// 获取文件
	oss::GetObjectOutcome outcome = ossClient_->getObject(
		oss::models::GetObjectRequest()
		.setBucket(bucket.toStdString())
		.setKey(key.toStdString()));

	if (!outcome.has_value())
	{
		qWarning() << __FUNCTION__ << "faild!";
		return "";
	}

	auto& body = outcome->getBody();

	std::string text((std::istreambuf_iterator<char>(*body)),
		std::istreambuf_iterator<char>());

	return QString::fromStdString(text);
}
