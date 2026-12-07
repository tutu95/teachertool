#ifndef TTABLEWIDGET_H
#define TTABLEWIDGET_H

#include <QWidget>
#include <QTableWidget>

class TtableWidget : public QTableView
{
    Q_OBJECT
public:
    explicit TtableWidget(QWidget *parent = nullptr);

signals:

};

#endif // TTABLEWIDGET_H
