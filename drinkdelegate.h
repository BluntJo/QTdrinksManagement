#ifndef DRINKDELEGATE_H
#define DRINKDELEGATE_H

#include <QStyledItemDelegate>
#include <QPainter>
#include<QStandardItemModel>
#include<QLabel>
#include<QSpinBox>
struct drinks{
  //文字
  QString name;
  //单价
  int price;
  //数目
  int num;
  //按钮
  QWidget *widget;
  //选择数目
  QSpinBox *widgetnum;
  //图片
  QLabel *pic;
} ;
Q_DECLARE_METATYPE(drinks)


class listViewDelegate : public QStyledItemDelegate
{
public:
    explicit listViewDelegate(QObject *parent = nullptr);
    void paint(QPainter *painter,
               const QStyleOptionViewItem &option,
               const QModelIndex &index)
               const override;
    QSize sizeHint(const QStyleOptionViewItem &option,
                   const QModelIndex &index)
                   const override;
};


//因为一个listView一般不会只有一个item，
//一个结构体只对应一个item，
//很多个item就是很多的结构体，
//所以弄成一个list

//记得包含头文件


#endif // DRINKDELEGATE_H
