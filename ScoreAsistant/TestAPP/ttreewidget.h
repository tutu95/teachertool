#ifndef TTREEWIDGET_H
#define TTREEWIDGET_H
#include <QWidget>

#include <QTreeView>
//#include <qstandarditemmodel.h>
class TtreeWidget : public QTreeView
{
    Q_OBJECT
public:
    explicit TtreeWidget(QWidget *parent = nullptr);
protected:
    TtreeWidget* tmpTree;
signals:
private:

};

#endif // TTREEWIDGET_H
