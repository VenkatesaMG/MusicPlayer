#ifndef IMAGEWIDGET_H
#define IMAGEWIDGET_H

#include <QWidget>
#pragma once
#include <QPixmap>

class ImageWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ImageWidget(QWidget *parent = nullptr);

    void setImage(const QString &path);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QPixmap pix;
};

#endif // IMAGEWIDGET_H
