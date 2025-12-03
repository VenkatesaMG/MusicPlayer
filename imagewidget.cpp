#include "imagewidget.h"
#include <QPainter>

ImageWidget::ImageWidget(QWidget *parent)
    : QWidget{parent}
{}

void ImageWidget::setImage(const QString &path){
    pix.load(path);
    update();
}

void ImageWidget::paintEvent(QPaintEvent *){
    QPainter p(this);
    if(!pix.isNull()){
        p.drawPixmap(rect(), pix);
    }
}
