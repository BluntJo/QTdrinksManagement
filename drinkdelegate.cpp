#include "drinkdelegate.h"
#include<QtWidgets>

//每个item的高度
#define LISTVIEW_ITEM_HEIGHT 80

listViewDelegate::listViewDelegate(QObject *parent) :
  QStyledItemDelegate(parent) {
}

void listViewDelegate::paint(QPainter *painter,
  const QStyleOptionViewItem &option,
  const QModelIndex &index)
  const {

    painter->restore();
    if(index.isValid())
       {
           painter->save();

           QVariant variant = index.data(Qt::UserRole+1);
           drinks data = variant.value<drinks>();
           int status = data.num;
           QStyleOptionViewItem viewOption(option);//用来在视图中画一个item

           QRectF rect;
           rect.setX(option.rect.x());
           rect.setY(option.rect.y());
           rect.setWidth( option.rect.width()-1);
           rect.setHeight(option.rect.height()-1);

           //QPainterPath画圆角矩形
           const qreal radius = 7;
           QPainterPath path;
           path.moveTo(rect.topRight() - QPointF(radius, 0));
           path.lineTo(rect.topLeft() + QPointF(radius, 0));
           path.quadTo(rect.topLeft(), rect.topLeft() + QPointF(0, radius));
           path.lineTo(rect.bottomLeft() + QPointF(0, -radius));
           path.quadTo(rect.bottomLeft(), rect.bottomLeft() + QPointF(radius, 0));
           path.lineTo(rect.bottomRight() - QPointF(radius, 0));
           path.quadTo(rect.bottomRight(), rect.bottomRight() + QPointF(0, -radius));
           path.lineTo(rect.topRight() + QPointF(0, radius));
           path.quadTo(rect.topRight(), rect.topRight() + QPointF(-radius, -0));

           if(option.state.testFlag(QStyle::State_Selected))

           {
               painter->setPen(QPen(Qt::blue));
               painter->setBrush(QColor(229, 241, 255));
               painter->drawPath(path);
           }
           else if(option.state.testFlag(QStyle::State_MouseOver))
           {
               painter->setPen(QPen(Qt::green));
               painter->setBrush(Qt::NoBrush);
               painter->drawPath(path);
           }
           else{
               painter->setPen(QPen(Qt::gray));
               painter->setBrush(Qt::NoBrush);
               painter->drawPath(path);
           }

           //绘制数据位置
           QRect NameRect = QRect(rect.left() +10, rect.top()+10, rect.width()-30, 20);
           QRect circle = QRect(NameRect.right(), rect.top()+10, 10, 10);
           QRect numRect = QRect(rect.left() +10, rect.bottom()-25, rect.width()-10, 20);
           QRect priceRect = QRect(rect.left() +10, rect.bottom()-50, rect.width()-10, 20);
           QRect spinRect = QRect(rect.left() +100, rect.bottom()-25, 40, 20);
           QRect picRect = QRect(rect.left() +100, rect.bottom()-130, 100, 100);

           //数量框
           if(data.widgetnum)
          { data.widgetnum->setGeometry(spinRect);
           data.widgetnum->show();
          }
           //选择框
           if(data.pic)
           { data.pic->setGeometry(picRect);
            data.pic->show();}


           if(status)
           {painter->setBrush(Qt::red);//
            painter->setPen(QPen(Qt::red));}
           else {painter->setBrush(Qt::gray);
               painter->setPen(QPen(Qt::gray));}

           painter->drawEllipse(circle);     //画圆圈 有则画红色 没有画灰色

          // if(status)
           painter->setPen(QPen(Qt::black));
           /*else
               painter->setPen(QPen(Qt::gray));*/
           painter->setFont(QFont("Times", 12, QFont::Bold));
           painter->drawText(NameRect,Qt::AlignLeft,data.name); //绘制名字

           if(!status)
          { painter->setPen(QPen(Qt::gray));
           /* data.widget->setDisabled(1);
            data.widgetnum->setDisabled(1);*/}
           else
           painter->setPen(QPen(Qt::black));
           painter->setFont(QFont("Times", 10));
           painter->drawText(numRect,Qt::AlignLeft,"现有数量:"+QString::number(data.num)); //绘制数量


           if(!status)
          painter->setPen(QPen(Qt::gray));
           else
           painter->setPen(QPen(Qt::black));
           painter->setFont(QFont("Times", 10));
           painter->drawText(priceRect,Qt::AlignLeft,"单价:"+QString::number(data.price)); //绘制单价

           painter->restore();
       }

}


QSize listViewDelegate::sizeHint(
    const QStyleOptionViewItem &option,
    const QModelIndex &index)
    const {
  Q_UNUSED(index)
  return QSize(160, 140);//option.rect.width()
}

