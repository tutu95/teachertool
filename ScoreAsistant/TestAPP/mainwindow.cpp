#include "mainwindow.h"
#include "ui_mainwindow.h"
//#include <QMainWindow>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLayout>
#include <qmdisubwindow.h>
#include <qmdiarea.h>
#include <qdebug.h>
#include <qfiledialog.h>
#include <qtextstream.h>
#include <QMouseEvent>
#include <QMetaEnum>
#include <QThread>
#include <QTimer>
#include <QMessageBox>
#include <qlabel.h>
#include <QFrame>
#include <utility>
#include <QDesktopWidget>
#include <QPushButton>
#include <QDateTime>
#include <QCoreApplication>
#include <QUuid>
#include <QTableView>
#include <QTreeWidgetItemIterator>
#include <QMap>
#include <QGraphicsLayoutItem>
#include <QListView>
#include <QComboBox>
#include <QtNetwork/QNetworkRequest>
#include <QtNetwork/QNetworkAccessManager>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QtNetwork/QNetworkReply>
#include <QUrlQuery>
#include <QTimer>
#include <QDir>
#include <QHeaderView>
#include <QValueAxis>
#include <QLineSeries>
#include <minmax.h>
#include <QSslSocket>
#include <QtGlobal>
using namespace QtCharts;
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //QMessageBox::information(00,0,QCoreApplication::applicationDirPath());
    QMdiArea* mdiArea=new QMdiArea(this);
    setCentralWidget(mdiArea);
    QMdiSubWindow* subWindow= new QMdiSubWindow(mdiArea);
    tform=new TFform(mdiArea->activeSubWindow());
    table=new TtableWidget();
    treeview=new TtreeWidget();
    InsertButton=new QPushButton();
    GradeButton=new QPushButton();
    ClassButton=new QPushButton();
    SendButton=new QPushButton();
    AnlaxityManjor=new QPushButton("报考分析");
    StudentPieContainers=new QLabel();
    GradeButton->setText("年级排名");
    ClassButton->setText("班级排名");
    SendButton->setText("发送成绩给家长");
    ScoreChampion=new QListWidget();
    ChooseClassOrGrade=new QComboBox();
    ChooseClassOrGrade->addItem("选择年级或班级");//取点击treevie中的值
    InsertButton->setText("插入学员考试分数");
    EditButton=new QPushButton();
    EditButton->setText("修改学员考试分数");
    SaveButton=new QPushButton("保存插入行分数");
    treeview->setMouseTracking(true);
    //QWidget* container =new QWidget(subWindow);
    subWindow->setWidget(tform);
   // tform->setMinimumSize(200,tform->height()*40);;

    //QRect rect=QApplication::desktop()->availableGeometry();
    //tform->setGeometry(rect);
    subWindow->showMaximized();
    subWindow->show();
    //setFixedSize(1200,560);
    setWindowTitle("分数助手");
    setWindowFlag(Qt::WindowMaximizeButtonHint,false);
    setWindowIcon(QIcon(":/school1.png"));
    setWindowState(Qt::WindowMaximized);

    QHBoxLayout* hLayout=new QHBoxLayout(tform);
    QVBoxLayout* intoLeftLayout=new QVBoxLayout(tform);
    QHBoxLayout* pieSeriesLayout=new QHBoxLayout(tform);
    QHBoxLayout* buttonLayout=new QHBoxLayout(tform);
    InsertButton->setFixedWidth(120);
    InsertButton->setFixedHeight(40);
    EditButton->setFixedWidth(120);
    EditButton->setFixedHeight(40);
    SaveButton->setFixedWidth(120);
    SaveButton->setFixedHeight(40);
    SaveButton->setHidden(true);

    ScoreGroupLayout=new QHBoxLayout();

    ScoreChampion->setFixedSize(275,280);

    ScoreGroupLayout->addWidget(ScoreChampion);
    ScoreButtonLayout=new QVBoxLayout();
    ScoreGroupLayout->addLayout(ScoreButtonLayout);

    ScoreButtonLayout->addWidget(ChooseClassOrGrade,Qt::AlignLeft);
    ScoreButtonLayout->addWidget(GradeButton,Qt::AlignLeft);
    ScoreButtonLayout->addWidget(ClassButton,Qt::AlignLeft);
    ScoreButtonLayout->addWidget(SendButton,Qt::AlignLeft);
    ScoreButtonLayout->addWidget(AnlaxityManjor,Qt::AlignLeft);
    ScoreGroupLayout->setAlignment(Qt::AlignCenter|Qt::AlignLeft);


    GradeButton->setFixedSize(100,40);
    ClassButton->setFixedSize(100,40);
    SendButton->setFixedSize(100,40);
    AnlaxityManjor->setFixedSize(100,40);
    ChooseClassOrGrade->setFixedSize(135,40);


    //ScoreButtonLayout->setAlignment(Qt::AlignCenter|Qt::AlignLeft);


    SendButton->setEnabled(false);
    AnlaxityManjor->setEnabled(false);
    //QMessageBox::information(0,0,QT_VERSION_STR);
    ScoreChart=new QChart();
    ScoreChart->legend()->setVisible(true);
    ScoreView=new QChartView(ScoreChart);
    ScoreView->resize(550,300);
    //ScoreView->show();***************弹出状图窗口
    ScoreLayout=new QHBoxLayout(tform);
    ScoreLayout->addWidget(ScoreView);
    StudentPieContainers->setFixedSize(552,300);
    StudentPieContainers->setLayout(ScoreLayout);


    intoLeftLayout->addLayout(buttonLayout);
    intoLeftLayout->addLayout(pieSeriesLayout);

    pieSeriesLayout->addWidget(StudentPieContainers);
    pieSeriesLayout->addLayout(ScoreGroupLayout);
    pieSeriesLayout->addLayout(ScoreButtonLayout);
    buttonLayout->addWidget(InsertButton);
    buttonLayout->addWidget(EditButton);
    buttonLayout->addWidget(SaveButton);
    buttonLayout->setAlignment(Qt::AlignLeft|Qt::AlignTop);
    intoLeftLayout->setAlignment(Qt::AlignTop);
    pieSeriesLayout->setAlignment(Qt::AlignTop|Qt::AlignLeft);

    //vLayout->stretch(1);

    //hLayout->stretch(1);
    //vLayout->stretch(1);
    //intoLeftLayout->stretch(2);
    hLayout->addWidget(treeview);
    intoLeftLayout->addWidget(table);
    //intoLeftLayout->stretch(3);
    hLayout->addLayout(intoLeftLayout);


    //vLayout
    QMenuBar* MenuBar=this->menuBar();
    QMenu* save= MenuBar->addMenu("保存");
    QAction* actsave=save->addAction("保存资料");
    menuBar()->addMenu(save);
    QMenu* reload= MenuBar->addMenu("重载");
    QAction* actload=reload->addAction("重载资料");
    menuBar()->addMenu(reload);

    QMenu* del= MenuBar->addMenu("删除");
    menuBar()->addMenu(del);
    QAction* actdel=del->addAction("删除学员");

    QMenu* build= MenuBar->addMenu("重建资料");
    menuBar()->addMenu(build);
    QAction* actbuild=build->addAction("重建资料");

    QMenu* exportdata= MenuBar->addMenu("导入");
    menuBar()->addMenu(exportdata);
    QAction* actexportdata=exportdata->addAction("单行导入资料");
    QAction* actexportdatabat=exportdata->addAction("多行导入资料");

    resave= MenuBar->addMenu("撤销");
    menuBar()->addMenu(resave);
    resavedata=resave->addAction("撤销操作");

    resavedata->setIcon((QIcon(":/export.png")));
    resavedata->setToolTip("撤销操作");
    actexportdata->setIcon((QIcon(":/export.png")));
    actexportdata->setToolTip("单行导入资料");
    actexportdatabat->setIcon((QIcon(":/importbat.png")));
    actexportdatabat->setToolTip("多行导入资料");

    actbuild->setIcon(QIcon(":/build.png"));
    actbuild->setToolTip("重建资料");
    actsave->setIcon(QIcon(":/save.png"));
    actsave->setToolTip("保存资料");
    actload->setIcon(QIcon(":/load.png"));
    actload->setToolTip("重载资料");
    actdel->setIcon(QIcon(":del.png"));
    actdel->setToolTip("删除学员");
    timer.setSingleShot(true);
    //connect(resavedata,&QAction::triggered,this,&MainWindow::IrevokemiddleFunc);
    //
connect(qApp, &QGuiApplication::applicationStateChanged, this, &MainWindow::onApplicationStateChanged);

connect(this,&MainWindow::NotUsefulReSave,this,&MainWindow::do_resave);
    connect(resavedata,&QAction::triggered,this,&MainWindow::do_resave);
    connect(actexportdata,&QAction::triggered,this,&MainWindow::do_Import);
    connect(actexportdatabat,&QAction::triggered,this,&MainWindow::do_Importbat);
    connect(actsave,&QAction::triggered,this,&MainWindow::do_Save);
    connect(actload,&QAction::triggered,this,&MainWindow::do_Load);
    connect(actbuild,&QAction::triggered,this,&MainWindow::do_build);
    connect(treeview,&TtreeWidget::clicked,this,&MainWindow::middleFunc);          //|这俩是
    connect(this,&MainWindow::NotUseful,this,&MainWindow::showTableInfo);      //|一对
    connect(InsertButton,&QPushButton::clicked,this,&MainWindow::InsertmiddleFunc);          //|这俩是
    connect(this,&MainWindow::NotUsefulInsertData,this,&MainWindow::btnInsertData);      //|一对
    connect(EditButton,&QPushButton::clicked,this,&MainWindow::EditmiddleFunc);          //|这俩是
    connect(this,&MainWindow::NotUsefulEditData,this,&MainWindow::btnEditData);      //|一对
    connect(SaveButton,&QPushButton::clicked,this,&MainWindow::SavemiddleFunc);
    connect(this,&MainWindow::NotUsefulSaveData,this,&MainWindow::SaveTable);
    connect(actdel,&QAction::triggered,this,&MainWindow::DelmiddleFunc);
    connect(this,&MainWindow::NotUsefulDel,this,&MainWindow::do_Del);
    connect(GradeButton,&QPushButton::clicked,this,&MainWindow::do_FindChampionGrade);
    connect(ClassButton,&QPushButton::clicked,this,&MainWindow::do_FindChampionClass);
    connect(SendButton,&QPushButton::clicked,this,&MainWindow::SendMsg);

connect(&m_webSocket, &QWebSocket::connected, this, &MainWindow::onWebSocketConnected); 
connect(&m_webSocket, &QWebSocket::textMessageReceived, this, &MainWindow::onTextMessageReceived); 
connect(&m_webSocket, &QWebSocket::disconnected, this, &MainWindow::onWebSocketDisconnected); // 建立连接 m_webSocket.open(QUrl("wss://api.bot.qq.com/websocket/"));

//resavedata
    connect(AnlaxityManjor,&QPushButton::clicked,this,&MainWindow::pressAnlaxity);//resavedata

   //





    QStatusBar* stateBar=this->statusBar();
    labState=new QLabel("");
    QFont sFont;
    sFont.setBold(true);
    labState->setStyleSheet("color:#00ff00");
    labState->setFont(sFont);
    stateBar->addWidget(labState);
//    QMdiSubWindow* subWindow= new QMdiSubWindow(mdiArea);

    //vLayout->addWidget(table);-

    //vLayout->addWidget()

    //deeplayout->addLayout(vLayout);
    //deeplayout->addLayout(hLayout);
    tabmodel=new QStandardItemModel(mdiArea->activeSubWindow());
    model=new QStandardItemModel(mdiArea->activeSubWindow());
    iSel=new QItemSelectionModel(model);
    table->setModel(tabmodel);
    iSel->setModel(model);
    treeview->setModel(model);
    treeview->setFixedWidth(200);
    //treeview->setFixedHeight(rect.height());
    table->setFixedHeight(600);
    table->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    table->setMinimumSize(500,200);
    tabmodel->setHorizontalHeaderLabels({"姓名","班级","数学","英语","语文","物理","化学","生物","历史","政治","地理","总分","文理科","考试日期"});
    for(int i=0;i<tabmodel->columnCount()-1;i++)
        table->setColumnWidth(i,60);
    HeaderView=table->horizontalHeader();

     connect(HeaderView,&QHeaderView::sectionClicked,this,[=](int logicalIndex)
     {
         int32_t iLine=0;
         double dAvgScore=0,dStu=0.0;
         QString str="",strAll="",strPathDir="";
         QStringList strList,strDirFilter,strFiles,strFileLine;
         bool bisdigit=false;
         QDir dir;
         QStandardItem* item;

         QFile file;
         if(tabmodel->rowCount()<=0)
             return;
         if(tabmodel->headerData(logicalIndex,Qt::Horizontal).toString()=="姓名"||tabmodel->headerData(logicalIndex,Qt::Horizontal).toString()=="班级"||tabmodel->headerData(logicalIndex,Qt::Horizontal).toString()=="文理科"||tabmodel->headerData(logicalIndex,Qt::Horizontal).toString()=="考试日期")
             return;
         item=model->itemFromIndex(lmIdx);
         if(item->parent()->parent()->parent()->parent()==nullptr||item->parent()->parent()==nullptr||item->parent()==nullptr)
             return ;
         if(item->parent()->parent()->parent()->parent()->text()=="**")//&&item->parent()->parent()->parent()!=nullptr&&item->parent()->parent()!=nullptr)
             strPathDir=QCoreApplication::applicationDirPath()+"/"+item->parent()->parent()->parent()->text()+item->parent()->parent()->text()+item->parent()->text();
         else
             return;
         dir.setPath(strPathDir);
         strDirFilter<<"*.txt";
         dir.setNameFilters(strDirFilter);
         strFiles=dir.entryList();
         AvgSubject.clear();
         StudentSubjectScore.clear();
         for(int32_t i=0;i<11;i++)
         {
            QStringList row;
            for(int32_t j=0;j<strFiles.count();j++)//取所有学生历史分数的当前iLine点击科目的分数平均分
            {
                file.setFileName(strPathDir+"/"+strFiles.at(j));
                file.open(QIODevice::Text|QIODevice::ReadOnly);
                QTextStream inStu(&file);
                strAll=inStu.readAll();
                strFileLine=strAll.split("\n");
                str=strFileLine.at(i);
                strList=str.split(" ");
                str=strList.at(logicalIndex+2);
                dAvgScore+=str.toDouble(&bisdigit);
                if(bisdigit==false)
                {
                    QMessageBox::information(0,"录入错误",strList.at(logicalIndex+2)+"——————不是数字");
                    return;
                }
                file.close();
            }
            dAvgScore/=strFiles.count();
            row.append(QString::number(dAvgScore));
            AvgSubject.append(row);
            dAvgScore=0.0;
         }
         file.setFileName(strPathDir+"/"+item->text()+".txt");
         file.open(QIODevice::Text|QIODevice::ReadOnly);
         QTextStream inStuSingle(&file);
         for(int32_t i=0;i<11;i++)
         {
            str=inStuSingle.readLine();
            if(str=="")
            {
                QMessageBox::information(0,"录入错误","未录入"+strPathDir+"/"+item->text()+".txt");
                return;
            }
            strList=str.split(" ");
            str=strList.at(logicalIndex+2);
            dStu=str.toDouble(&bisdigit);
            if(bisdigit==false)
            {
                QMessageBox::information(0,"录入错误",strList.at(logicalIndex+2)+"——————不是数字");
                return;
            }
            StudentSubjectScore.append(str);
         }
         str="";
         file.close();
         //for(int i=0;i<AvgSubject.count();i++)
            // QMessageBox::information(0,0,AvgSubject[i][0]);
        // QMessageBox::information(0,0,AvgSubject[1][0]);//*******************注意列只取一列所以下标必须是0！！
        TrendPhoto(str,ScoreChart,AvgSubject,StudentSubjectScore,item->text()+"：成绩趋势",tabmodel->headerData(logicalIndex,Qt::Horizontal).toString());
     });
    //定义个菜单 3个动作 “新建目录”新建-> 年届、班级 “删除目录”不是班级节点setenable(false) “删除学员”是学员节点SET_ENABLE（true）

    /*QFile ftmp(QCoreApplication::applicationDirPath()+"/1.txt");
    ftmp.open(QIODevice::WriteOnly|QIODevice::Text);
    QTextStream out(&ftmp);
    out.setCodec("G8K");
    //out<<"成都市第十五中学"<<"2005届"<<"高三一班"<<"张伟"<<"李娜"<<"王强"<<"刘芳"<<"成明"<<"杨静"<<"赵亮"<<"周洺"<<"吴徉"<<"孙莉"<<"\n"<<endl;
    /

    out<<"成都市第十五中学"<<"2007届"<<"高一四班"<<"王磊"<<"张婷娜"<<"李浩"<<"陈美凤"<<"白雪"<<"周织"<<"全莉"<<"孔方"<<"夏雨"<<"焦挺"<<"\n"<<endl;
    out<<"成都市第十五中学"<<"2005届"<<"高三一班"<<"张伟"<<"李娜"<<"王强"<<"刘芳"<<"成明"<<"杨静"<<"赵亮"<<"周洺"<<"吴徉"<<"孙莉"<<"\n"<<endl;
    //
    ftmp.close();
    */
    //QString str=QFileDialog::getOpenFileName(this,"打开文件",QDir::currentPath(),tr("资料文件（*.lst）"));
    this->setWindowIcon(QIcon(":/2.png"));
    this->setWindowTitle("查分助手");
m_heartbeatTimer = new QTimer(this); m_heartbeatTimer->setInterval(40000);
    showInfo(model,treeview);
}


MainWindow::~MainWindow()
{
    delete ui;
}
bool MainWindow::AddNodes(QStandardItem* paramItem,QStandardItem* paramPreItem,QVariant paramdata,QModelIndex mIdx,TtreeWidget* tTreeview)
{
//QMessageBox::information(0,0,0,0);
    if(paramdata.toString()=="班级")
    {
        if(bClickStu==true)
            return false;
        LookAtClass=model->itemFromIndex(mIdx)->text();
        bAddSGCS=true;
        if(bStudent==true||bClickClass==true)
            return -1;
        //if(bAdditemClass==false)
        //      return -1;
        paramItem=new QStandardItem("左键双击添加班级");
        NewAdditemClass=paramItem;
        Q_UNUSED(paramItem);
        paramItem->setData("班级",Qt::UserRole+1);
        paramItem->setIcon(QIcon(":/class.png"));

        if(NewAdditemGrade)
        {
            NewAdditemGrade->appendRow(paramItem);
        }
        else if(bClickGrade==false&&bClickSchool==false)
        {
            paramPreItem->appendRow(paramItem);
        }
        else if(bClickGrade==false&&bClickSchool==true)
        {
            QMessageBox::information(0,"添加年届","学校已建立，年届未建立,要建立年届！");
            return false;
        }
        mIdx=paramItem->index();
        //QMessageBox::information(0,0,QString::number(mIdx.row()), 0,0,0);
        tTreeview->scrollTo(mIdx);
        tTreeview->setCurrentIndex(mIdx);
        tTreeview->edit(mIdx);
        tTreeview->setFocusPolicy(Qt::StrongFocus);
        tTreeview->setCursor(Qt::IBeamCursor);
        tTreeview->setFocus();
        paramItem->setIcon(QIcon(":/class.png"));
        paramItem->setToolTip("现在建立班级吧");
        paramItem->setData(QColor(82,255,54),Qt::BackgroundColorRole);
        setColor("*现在建立班级吧*",stateBar);
        bClickClass=true;

    }
    else if(paramdata.toString()=="年届")
    {
        if(bClickClass==true)
            return false;
        LookAtGrade=model->itemFromIndex(mIdx)->text();
        bAddSGCS=true;
        if(bStudent==true||bClickGrade==true)
            return false;
        //if(bAdditemGrade==false)
        //    return -1;
        paramItem=new QStandardItem("左键双击添加年届");
        NewAdditemGrade=paramItem;
        Q_UNUSED(paramItem);
        paramItem->setData("年届",Qt::UserRole+1);
        paramItem->setIcon(QIcon(":/grade.png"));
        if(NewAdditemSchool!=nullptr)
            NewAdditemSchool->appendRow(paramItem);
        else if(NewAdditemSchool==nullptr)
            paramPreItem->appendRow(paramItem);
        mIdx=paramItem->index();
        tTreeview->scrollTo(mIdx);
        tTreeview->setCurrentIndex(mIdx);
        tTreeview->edit(mIdx);
        tTreeview->setFocusPolicy(Qt::StrongFocus);
        tTreeview->setCursor(Qt::IBeamCursor);
        tTreeview->setFocus();
        paramItem->setIcon(QIcon(":/grade.png"));
        paramItem->setToolTip("现在建立年届吧");
        paramItem->setData(QColor(82,255,54),Qt::BackgroundColorRole);
        setColor("*添加新的年届*",stateBar);
        bClickGrade=true;
        //QMessageBox::information(0,0,NewAdditemGrade->text()+"123");
    }
    else if(paramdata.toString()=="学校")
    {
        if(bClickGrade==true)
            return false;
        bAddSGCS=true;
        if(bStudent==true||bClickSchool==true)
            return false;
        paramItem=new QStandardItem("左键双击添加学校");
        NewAdditemSchool=paramItem;
        Q_UNUSED(paramItem);
        paramItem->setData("学校",Qt::UserRole+1);
        paramItem->setIcon(QIcon(":/school1.png"));
        paramPreItem->appendRow(paramItem);
        mIdx=paramItem->index();
        tTreeview->scrollTo(mIdx);
        tTreeview->setCurrentIndex(mIdx);
        tTreeview->edit(mIdx);
        tTreeview->setFocusPolicy(Qt::StrongFocus);
        tTreeview->setCursor(Qt::IBeamCursor);
        tTreeview->setFocus();
        paramItem->setIcon(QIcon(":/school1.png"));
        paramItem->setToolTip("现在建立学校吧");
        paramItem->setData(QColor(82,255,54),Qt::BackgroundColorRole);
        setColor("现在建立学校吧", stateBar);
        bClickSchool=true;
    }
    else if(paramdata.toString()=="学生")
    {
        if(singleAdd==false)
        {
            singleAdd=true;
            if(bClickClass==true)
            {
               bStudentGreen=true;
               paramItem=new QStandardItem("左键双击添加学生");
               NewAdditemStudent=paramItem;
               StudentVector.push_back(NewAdditemStudent);
               Q_UNUSED(paramItem);
               paramItem->setData("学生",Qt::UserRole+1);
               paramItem->setIcon(QIcon(":/1.png"));
               //QMessageBox::information(0,0,0,0);
               if(NewAdditemClass!=nullptr)
                   NewAdditemClass->appendRow(paramItem);
               else if(NewAdditemClass==nullptr)
                   QMessageBox::information(0,0,"123");
               mIdx=paramItem->index();//新建子节点索引
               //QMessageBox::information(0,0,QString::number(mIdx.row()), 0,0,0);
               tTreeview->scrollTo(mIdx);
               tTreeview->setCurrentIndex(mIdx);
               tTreeview->edit(mIdx);
               tTreeview->setFocusPolicy(Qt::StrongFocus);
               tTreeview->setCursor(Qt::IBeamCursor);
               tTreeview->setFocus();
               paramItem->setIcon(QIcon(":/1.png"));
               paramItem->setToolTip("现在建立学生吧");

               paramItem->setData(QColor(82,255,54),Qt::BackgroundColorRole);
               Reditem.push_back(iTemandmIdx{paramItem,mIdx.parent().parent().parent().row()});
               isOpenRow.push_back(iTemandString{NewAdditemClass,NewAdditemClass->parent()->parent()->text()});
               labState=new QLabel("添加班级新同学");
               bClickStu=true;
//                  setColor("*添加班级新同学*",stateBar)
            }
            else if(bStudentGreen==false)
            {
                if(bClickClass==false&&bClickGrade==false&&bClickSchool==false)
                {
                    bStudent=true;
                    paramItem=new QStandardItem("左键双击添加学生");
                    NewAdditemStudent=paramItem;
                    StudentVector.push_back(NewAdditemStudent);
                    Q_UNUSED(paramItem);
                    paramItem->setData("学生",Qt::UserRole+1);
                    paramPreItem->appendRow(paramItem);
                    mIdx=paramItem->index();
                    tTreeview->scrollTo(mIdx);
                    tTreeview->setCurrentIndex(mIdx);
                    tTreeview->edit(mIdx);
                    tTreeview->setFocusPolicy(Qt::StrongFocus);
                    tTreeview->setCursor(Qt::IBeamCursor);
                    tTreeview->setFocus();
                    paramItem->setIcon(QIcon(":/1.png"));
                    paramItem->setToolTip("现在建立学生吧");
                    paramItem->setData(QColor(255,82,54),Qt::BackgroundColorRole);
                    labState=new QLabel("添加新的班级学生");
                    setColor("<添加新的班级学生>",stateBar);
                    Reditem.push_back(iTemandmIdx{paramItem,mIdx.parent().parent().parent().row()});
                    isOpenRow.push_back(iTemandString{paramItem,paramItem->parent()->parent()->parent()->text()});
                    if(Reditem.count()>=2)
                    {
                        if(Reditem[Reditem.count()-2].item->parent()!=Reditem[Reditem.count()-1].item->parent())
                        {
                            paramItem->clearData();
                            paramPreItem->removeRow(paramItem->row());
                            Reditem.pop_back();
                            isOpenRow.pop_back();
                            //paramPreItem->removeRow(paramItem->parent()->rowCount()-1);
                                //QMessageBox::information(0,0,QString::number(Reditem.count()));
                            QMessageBox::information(0,"添加信息","先完成当前班级未添加的学生吧，添加完成要记得保存生效");
                            return false;
                        }
                    }
                    bClickStu=true;
                }
            }
        }
    }
}


bool MainWindow::eventFilter(QObject* watched, QEvent* event)
{
    qint64 longTouchTime=0;
    if(watched==treeview->viewport())
    {
       if(event->type()==QTouchEvent::TouchBegin)
       {
           QTouchEvent* touchEvent=static_cast<QTouchEvent*>(event);
           if(!touchEvent->touchPoints().isEmpty())
           {
               mIdx=treeview->indexAt(touchEvent->touchPoints().first().pos().toPoint());
               if(!mIdx.isValid)
                   return;
lmIdx=rmIdx=mIdx;
               auto iItemdata=mIdx.data(Qt::UserRole+1);
               treeview->setCurrentIndex(mIdx);
               QStandardItem* LastNode=model->itemFromIndex(mIdx);
               QStandardItem* parentNode=LastNode->parent();
               timer.start(700);          longTouchTime=QDateTime::currentMSecsSinceEpoch();
               if(bUrge==false)
               {
           connect(m_heartbeatTimer, &QTimer::timeout, this, &MainWindow::sendHeartbeat);
bUrge=true;
              
   Connect(&timer,&QTimer::timeout,this,[=]()
               {
                   if(iItemdata.toString()=="班级")
                        AddNodes(LastNode,parentNode,iItemdata,mIdx,treeview);
                   if(iItemdata.toString()=="年届")
                        AddNodes(LastNode,parentNode,iItemdata,mIdx,treeview);
                   if(iItemdata.toString()=="学生")
                        AddNodes(LastNode,parentNode,iItemdata,mIdx,treeview);
                   if(iItemdata.toString()=="学校")
                        AddNodes(LastNode,parentNode,iItemdata,mIdx,treeview);
               });
               }
           }
        }
       else if(event->type()==QTouchEvent::TouchEnd)
       {
           QTouchEvent* touchEvent=static_cast<QTouchEvent*>(event);
           qint64 duration=QDateTime::currentMSecsSinceEpoch()-longTouchTime;
           if(duration<700)
           {
               timer.stop();
               lmIdx=treeview->indexAt(touchEvent->touchPoints().first().pos().toPoint());
               table->setCurrentIndex(lmIdx);
           }
       }
       else if(event->type()==QEvent::MouseButtonPress)//QEvent::MouseButtonPress)
       {
           QMouseEvent* mEvent=static_cast<QMouseEvent*>(event);
           QStandardItem* StudentNode;
           QStandardItem* ClassNode;
           QStandardItem* SchoolNode;
           QStandardItem* GradeNode;
           QStandardItem* CurrentNode;
           QStandardItem* JudgeNode;

           if(mEvent->button()==Qt::RightButton)
           {
              mIdx=treeview->indexAt(mEvent->pos());
              rmIdx=mIdx;
              auto iItemdata=mIdx.data(Qt::UserRole+1);
              treeview->setCurrentIndex(mIdx);
              QStandardItem* LastNode=model->itemFromIndex(mIdx);
              QStandardItem* parentNode=LastNode->parent();
              //QMessageBox::information(0,0,LastNode->data(Qt::UserRole+1).toString(),0);
              ClassNode=nullptr;GradeNode=nullptr;SchoolNode=nullptr;StudentNode=nullptr;//无用的代码，消除警告
              if(iItemdata.toString()=="班级")
                  AddNodes(LastNode,parentNode,iItemdata,mIdx,treeview);
              if(iItemdata.toString()=="年届")
                  AddNodes(LastNode,parentNode,iItemdata,mIdx,treeview);
              if(iItemdata.toString()=="学生")
                  AddNodes(LastNode,parentNode,iItemdata,mIdx,treeview);
              if(iItemdata.toString()=="学校")
                  AddNodes(LastNode,parentNode,iItemdata,mIdx,treeview);
           }
           else if(mEvent->button()==Qt::LeftButton)
           {
               lmIdx=treeview->indexAt(mEvent->pos());
               table->setCurrentIndex(lmIdx);
               //QMessageBox::information(0,0,0,0,0,0);
           }
       }
    }
    return QObject::eventFilter(watched,event);
    //StudentVector.remove(1)
    //StudentVector[0]->removeRow(StudentVector[0]->row());
}
void MainWindow::closeEvent(QCloseEvent* event)
{
   //event->accept();
    bool bfree=false;bool isNullptr=false;
    QMessageBox::StandardButton reply;
    for(int i=0;i<StudentVector.size();i++)
    {
        if(StudentVector[i]==nullptr)
            isNullptr=true;
        if(StudentVector[i]->text()=="左键双击添加学生")
            bfree=true;
    }

    if(NewAdditemStudent==nullptr&&NewAdditemSchool==nullptr&&NewAdditemClass==nullptr&&isNullptr==true)
       event->accept();
   if(NewAdditemSchool!=nullptr)
    {
        if(NewAdditemSchool->text()=="左键双击添加学校")
        goto MessageBox;
    }
    if(NewAdditemGrade!=nullptr)
    {
        if(NewAdditemGrade->text()=="左键双击添加年届")
        goto MessageBox;
    }
    if(NewAdditemClass!=nullptr)
    {
        if(NewAdditemClass->text()=="左键双击添加班级")
        goto MessageBox;
    }
    if(bfree==true)
    {
        if(NewAdditemStudent->text()=="左键双击添加学生")
        goto MessageBox;
    }
 MessageBox:

    reply=QMessageBox::question(0,"项目未设置完毕，要保存吗","不保存就退出吗?",QMessageBox::Yes|QMessageBox::No);
        {
           if(reply==QMessageBox::Yes)
           {
               event->accept();
           }
           else
           {
               event->ignore();
           }
        }
}
void MainWindow::do_Save()
{

    QFile frtmp;
    bool isNullptr=false;
    for(int i=0;i<StudentVector.size();i++)
    {
        if(StudentVector[i]==nullptr)
            isNullptr=true;
    }
    if(bStudent==true)
    {
         QFile srwtmp;
        //QVector<iTemandString> iSchool;
        //QVector<iTemandString> iGrade;
        //QVector<iTemandString> iClass;
        //QVector<iTemandString> iStudent;
        QString stmp="";
        QString str="";
        int32_t iLineNum=0;int32_t iSchool=0;int32_t iClass=0;
        QVector<QString> sAdd;
        //int32_t iSeparator=0;
        srwtmp.setFileName((QCoreApplication::applicationDirPath()+"/1.txt"));
        srwtmp.open(QIODevice::Text|QIODevice::ReadOnly);//|QIODevice::Append);
        QTextStream in(&srwtmp);
        QStringList str1={0};QStringList str2;QString str3="";
        QString sFinal="";QString st;QStringList strListFinal;QStringList tmpList;
        QVector<int32_t> iDont;
        //FindAllItem(itemRoot);
        //QString::number(
        st.clear();str1.clear();str2.clear();
        strListFinal=in.readAll().split("\n");
        in.seek(0);
        str=in.readAll();
        str1=str.split("\n");
        str3=isOpenRow[0].School;
        for(int32_t j=0;j<str1.count();j++)
        {
            //
            iSchool=str1[j].indexOf(str3);
            if(iSchool!=-1)
            {
                iLineNum=j;
                break;
            }
        }

        for(int32_t j=iLineNum;j<str1.count();j++)
        {
            iClass=str1[j].indexOf(Reditem[0].item->parent()->text());
            //QMessageBox::information(0,0,Reditem[0].item->parent()->text());
            if(iClass!=-1)
            {
                iLineNum=j;
                break;
            }
        }
        str3=str1.at(iLineNum);
        //QMessageBox::information(0,0,QString::number(Reditem.count()));
        for(int j=0;j<Reditem.count();j++)
             str3+=" "+Reditem.at(j).item->text();
        spleContent="*"+str1.at(iLineNum)+"*";
        spleContent=spleContent.trimmed();
        str3=str3.trimmed();
        sChanged="+"+str3+"+";
        str1.replace(iLineNum,str3);
        iRevokeActLine=QString::number(iLineNum);
        sActive="replace";//*********************************************************************************************
        str3=str1.join("\n");
        //QMessageBox::information(0,0,str3);
        srwtmp.setFileName((QCoreApplication::applicationDirPath()+"/1.txt"));
        srwtmp.open(QIODevice::Text|QIODevice::WriteOnly);
        QTextStream out(&srwtmp);
        //inout.seek(0);
        out<<str3.trimmed();
        WriteActive(sChanged,sActive,iRevokeActLine,QCoreApplication::applicationDirPath()+"/1.txt",spleContent,"false");
        srwtmp.close();
        model->clear();
        tabmodel->clear();
        showInfo(model,treeview);
     return;
    }

    if(NewAdditemSchool!=nullptr&&NewAdditemGrade!=nullptr&&NewAdditemClass!=nullptr&&isNullptr==false)
    {
        //QMessageBox::information(0,0,NewAdditemSchool->text(),0);
        for(int i=0;i<NewAdditemSchool->parent()->rowCount()-1;i++)
        {
            if(NewAdditemSchool->text()==NewAdditemSchool->parent()->child(i,0)->text())
            {
                QMessageBox::information(0,"学校重复",NewAdditemSchool->text()+" 学校名已存在！重新输入学校名。");
                mIdx=NewAdditemSchool->index();
                treeview->scrollTo(mIdx);
                treeview->setCurrentIndex(mIdx);
                treeview->edit(mIdx);
                treeview->setFocusPolicy(Qt::StrongFocus);
                NewAdditemSchool->setToolTip("");
                NewAdditemSchool->setText(" ");
                NewAdditemSchool->setData(QColor(Qt::yellow),Qt::BackgroundColorRole);
                treeview->setCursor(Qt::IBeamCursor);
                treeview->setFocus();
                NewAdditemSchool->setIcon(QIcon(":/class.png"));
                NewAdditemSchool->setToolTip("");
                NewAdditemSchool->setText(" ");
                NewAdditemSchool->setData(QColor(Qt::yellow),Qt::BackgroundColorRole);
                setColor("*学校名重复*",stateBar);
            }
        }
        QString str="";
        QFile frwtmp;
        frwtmp.setFileName(QCoreApplication::applicationDirPath()+"/1.txt");
        frwtmp.open(QIODevice::Text|QIODevice::WriteOnly|QIODevice::Append);
        QTextStream out(&frwtmp);
        out.setCodec("GBK");
        sActive="Append";
        //frwtmp.setFileName(0);
        frwtmp.seek(0);
        out.seek(0);
        str="\n"+NewAdditemSchool->text()+"School "+NewAdditemGrade->text()+"Grade "+NewAdditemClass->text()+" ";
        for(int j=0;j<StudentVector.count();j++)
            str+=StudentVector[j]->text()+" ";
        str=str.trimmed();
        sChanged="+"+str+"+";
        spleContent="**";
        iRevokeActLine=QString::number(1);
        str=str.trimmed();
        out<<str<<"\n";;
        WriteActive(sChanged,"Append",iRevokeActLine,"{"+QCoreApplication::applicationDirPath()+"/1.txt}","","false");
        frwtmp.close();
        model->clear();
        //tabmodel->clear();
        showInfo(model,treeview);
    }
  if(NewAdditemSchool==nullptr&&NewAdditemGrade!=nullptr&&NewAdditemClass!=nullptr&&isNullptr==false)//年届
    {
      for(int i=0;i<NewAdditemGrade->parent()->rowCount()-1;i++)
      {
          if(NewAdditemGrade->text()==NewAdditemGrade->parent()->child(i,0)->text())
          {
              QMessageBox::information(0,"年届重复",NewAdditemGrade->text()+"年届已存在！重新输入年届。");
              mIdx=NewAdditemGrade->index();
              treeview->scrollTo(mIdx);
              treeview->setCurrentIndex(mIdx);
              treeview->edit(mIdx);
              treeview->setFocusPolicy(Qt::StrongFocus);
              NewAdditemGrade->setToolTip("");
              NewAdditemGrade->setText(" ");
              NewAdditemGrade->setData(QColor(Qt::yellow),Qt::BackgroundColorRole);
              treeview->setCursor(Qt::IBeamCursor);
              treeview->setFocus();
              NewAdditemGrade->setIcon(QIcon(":/class.png"));
              NewAdditemGrade->setToolTip("");
              NewAdditemGrade->setText(" ");
              NewAdditemGrade->setData(QColor(Qt::yellow),Qt::BackgroundColorRole);
              setColor("*年届重复*",stateBar);
          }
      }
        QString str;QStringList str1;QString str3="";
        int32_t iLineNum=0;int32_t iSchool=0;int32_t iClass=0;
        QStringList strListAll;QString strAll="";QString tmp="";
        QFile frwtmp;
        frwtmp.setFileName((QCoreApplication::applicationDirPath()+"/1.txt"));
        frwtmp.open(QIODevice::Text|QIODevice::ReadOnly);
        QTextStream in(&frwtmp);
        in.setCodec("GBK");
        str=in.readAll();
        str1=str.split("\n");
        if(isOpenRow.isEmpty())
        {
            QMessageBox::information(0,"录入年届","输入学员为空，要输入学员");
            return;
        }
        str3=isOpenRow[0].School;
        for(int32_t j=0;j<str1.count();j++)
        {
            iSchool=str1[j].indexOf(str3);
            if(iSchool!=-1)
            {
                iLineNum=j;
                break;
            }
        }
        //QMessageBox::information(0,0,QString::number(iLineNum),0);
        for(int32_t j=iLineNum;j<str1.count();j++)
        {
            //QMessageBox::information(0,0,LookAtGrade);
            iClass=str1[j].indexOf(LookAtGrade);
            if(iClass!=-1)
            {
                iLineNum=j;
                break;
            }
        }
        for(int32_t j=iLineNum+1;j<str1.count();j++)
        {
            iClass=str1[j].indexOf("Grade ");
            if(iClass!=-1)
            {
                iLineNum=j-1;
                break;
            }
        }
        spleContent="*"+str1[iLineNum+1]+"*";
        str=NewAdditemGrade->text()+"Grade "+NewAdditemClass->text();
        for(int j=0;j<Reditem.count();j++)
             str+=" "+Reditem.at(j).item->text();
        str=str.trimmed();
        str1.insert(iLineNum+1,str);
        sChanged="+"+str+"+";
        iRevokeActLine=QString::number(iLineNum);

        sActive="Insert";
        str3=str1.join("\n");
        //QMessageBox::information(0,0,str3);
        frwtmp.setFileName((QCoreApplication::applicationDirPath()+"/1.txt"));
        //RevokeFile=QCoreApplication::applicationDirPath()+"/1.txt";
        frwtmp.open(QIODevice::Text|QIODevice::WriteOnly);
        QTextStream out(&frwtmp);
        frwtmp.seek(0);
        out<<str3.trimmed();
        WriteActive(sChanged,sActive,iRevokeActLine,"{"+QCoreApplication::applicationDirPath()+"/1.txt}",spleContent,"false");
        frwtmp.close();
        model->clear();
        //tabmodel->clear();
        showInfo(model,treeview);
    }
    if(NewAdditemSchool==nullptr&&NewAdditemGrade==nullptr&&NewAdditemClass!=nullptr&&isNullptr==false)
    {
        for(int i=0;i<NewAdditemClass->parent()->rowCount()-1;i++)
        {
            if(NewAdditemClass->text()==NewAdditemClass->parent()->child(i,0)->text())
            {
                QMessageBox::information(0,"班级重复",NewAdditemClass->text()+"班级已存在！重新输入班级。");
                mIdx=NewAdditemClass->index();
                treeview->scrollTo(mIdx);
                treeview->setCurrentIndex(mIdx);
                treeview->edit(mIdx);
                treeview->setFocusPolicy(Qt::StrongFocus);
                NewAdditemClass->setToolTip("");
                NewAdditemClass->setText(" ");
                NewAdditemClass->setData(QColor(Qt::yellow),Qt::BackgroundColorRole);
                treeview->setCursor(Qt::IBeamCursor);
                treeview->setFocus();
                NewAdditemClass->setIcon(QIcon(":/class.png"));
                NewAdditemClass->setToolTip("");
                NewAdditemClass->setText(" ");
                NewAdditemClass->setData(QColor(Qt::yellow),Qt::BackgroundColorRole);
                setColor("*班级重复*",stateBar);
            }
        }
        QString str;QStringList str1;QString str3="";
        int32_t iLineNum=0;int32_t iSchool=0;int32_t iClass=0;
        QStringList strListAll;QString strAll="";QString tmp="";
        QFile frwtmp;
        frwtmp.setFileName((QCoreApplication::applicationDirPath()+"/1.txt"));
        frwtmp.open(QIODevice::Text|QIODevice::ReadOnly);
        QTextStream in(&frwtmp);
        in.setCodec("GBK");
        str=in.readAll();
        str1=str.split("\n");
        if(isOpenRow.isEmpty())
        {
            QMessageBox::information(0,"录入班级","输入学员为空，要输入学员");
            return;
        }
        str3=isOpenRow[0].School;
        for(int32_t j=0;j<str1.count();j++)
        {
            iSchool=str1[j].indexOf(str3);
            if(iSchool!=-1)
            {
                iLineNum=j;
                break;
            }
        }
        //QMessageBox::information(0,0,QString::number(iLineNum),0);
        for(int32_t j=iLineNum;j<str1.count();j++)
        {
            //QMessageBox::information(0,0,LookAtGrade);
            iClass=str1[j].indexOf(LookAtClass);
            if(iClass!=-1)
            {
                iLineNum=j;
                break;
            }
        }
        str=NewAdditemClass->text()+" ";
        for(int j=0;j<Reditem.count();j++)
             str+=Reditem.at(j).item->text()+" ";
        str=str.trimmed();
        spleContent="*"+str1[iLineNum+1]+"*";
        str1.insert(iLineNum+1,str);
        sChanged="+"+str+"+";
        sActive="Insert";
        str3=str1.join("\n");
        iRevokeActLine=QString::number(iLineNum+1);
        frwtmp.setFileName((QCoreApplication::applicationDirPath()+"/1.txt"));
        frwtmp.open(QIODevice::Text|QIODevice::WriteOnly);
        QTextStream out(&frwtmp);
        frtmp.seek(0);
        out<<str3.trimmed();
        WriteActive(sChanged,sActive,iRevokeActLine,"{"+QCoreApplication::applicationDirPath()+"/1.txt}",spleContent,"false");
        frwtmp.close();
        model->clear();
        tabmodel->clear();
        showInfo(model,treeview);
    }
    if(isNullptr==false)
    {
        if(NewAdditemSchool!=nullptr&&NewAdditemGrade==nullptr&&NewAdditemClass==nullptr)
           QMessageBox::information(0,"项目未设置完毕，年届、班级为空不能保存","项目未设置完毕，学校为空不能保存，设置完毕才能保存",0,0,0,0);
        else if(NewAdditemSchool!=nullptr&&NewAdditemGrade==nullptr&&NewAdditemClass!=nullptr)
           QMessageBox::information(0,"项目未设置完毕，年届为空不能保存","项目未设置完毕，年届为空不能保存，设置完毕才能保存",0,0,0,0);
        else if(NewAdditemSchool!=nullptr&&NewAdditemGrade!=nullptr&&NewAdditemClass==nullptr)
           QMessageBox::information(0,"项目未设置完毕，班级为空不能保存","项目未设置完毕，班级为空不能保存，设置完毕才能保存",0,0,0,0);

    }
    else if(isNullptr==true)
        QMessageBox::information(0,"项目未设置完毕，学员为空不能保存","项目未设置完毕，学员为空不能保存，设置完毕才能保存",0,0,0,0);
    //frtmp.close();

}
void MainWindow::do_Load()
{
      model->clear();
      tabmodel->clear();
      bisEdit=false;
      bisInsert=false;
      InsertButton->setHidden(false);
      EditButton->setHidden(false);
      SaveButton->setHidden(true);
      model->clear();
      tabmodel->clear();
      showInfo(model,treeview);
}
void MainWindow::do_build()
{
    QDateTime dt;
    QString backup1=QCoreApplication::applicationDirPath()+"/backup-1-";
    QString backup2=QCoreApplication::applicationDirPath()+"/backup-a-";
    QString backup3=QCoreApplication::applicationDirPath()+"/backup-xml-";
    backup1+=dt.currentDateTime().toString("yyyyMMddhhmmss");
    backup1+=".bak";

    backup2+=dt.currentDateTime().toString("yyyyMMddhhmmss");
    backup2+=".bak";
    backup3+=dt.currentDateTime().toString("yyyyMMddhhmmss");
    backup3+=".bak";
    QFile::copy(QCoreApplication::applicationDirPath()+"/1.txt",backup1);
    QFile::copy(QCoreApplication::applicationDirPath()+"/a.txt",backup2);
    QFile::copy(QCoreApplication::applicationDirPath()+"/revokelog.xml",backup3);

    QFile file;
    file.setFileName(QCoreApplication::applicationDirPath()+"/1.txt");
    QString str="";
    QTextStream out(&file);
    file.open(QIODevice::Text|QIODevice::WriteOnly);
    out<<"成都市第十五中学School 1997届Grade 初一四班 边形战士";
    //file.flush();
    file.close();
    file.setFileName(QCoreApplication::applicationDirPath()+"/a.txt");
    str="";
    file.open(QIODevice::Text|QIODevice::WriteOnly);
    out<<"成都市第十五中学School 1997届Grade 初一四班 六边形战士 150 150 150 150 150 150 150 150 150 900 文理双修";
    //file.flush();
    file.close();
    file.setFileName(QCoreApplication::applicationDirPath()+"/revokelog.xml");
    str="";
    file.open(QIODevice::Text|QIODevice::WriteOnly);
    out<<"";

}
void MainWindow::DelmiddleFunc()
{
    emit NotUsefulDel(lmIdx,tabmodel);
}
void MainWindow::do_Del(QModelIndex lmIdx,QStandardItemModel* tabmodel)
{
    QStringList strList;
    QString strName="";
    QString strFind="";
    QString strAll="";
    QStringList strListAll;
    QStandardItem* item;
    QString strRow="";
    int32_t iLineNum=0;
    int iResultsgc=-1;
    int iResultname=-1;
    int iDelCount=-1;
    int32_t iName=0;
    int32_t iDelClassorGradeorSchool=0;
    QFile file;
    file.setFileName(QCoreApplication::applicationDirPath()+"/1.txt");
    file.open(QIODevice::ReadOnly|QIODevice::Text);
    QTextStream in(&file);
    strAll=in.readAll();
    strListAll=strAll.split("\n");
    if(lmIdx.isValid()&&lmIdx.data(Qt::UserRole+1)=="学生")
    {
       item=model->itemFromIndex(lmIdx);
       strName=item->text();
       iName=item->row();
       strFind=item->parent()->parent()->parent()->text()+"School ";
       for(int i=0;i<strListAll.count();i++)
       {
           iResultsgc=strListAll[i].indexOf(strFind);
           if(iResultsgc!=-1)
           {
               iLineNum=i;
               break;
           }
       }
       for(int j=iLineNum;j<strListAll.count();j++)
       {
           iResultname=strListAll[j].indexOf(item->parent()->text());
            if(iResultname!=-1)
            {
                 iLineNum=j;
                 strRow=strListAll[iLineNum];
                 break;
            }
       }
       QStringList tmp;
       int itmp=0;
       tmp=strRow.split(" ");
       for(int i=0;i<strRow.count();i++)
       {
           if(tmp[i]==item->text())
               break;
           itmp++;
       }
       if(strRow.indexOf("School ")!=-1&&strRow.indexOf("Grade ")!=-1)
           itmp-=3;
       else if(strRow.indexOf("School ")==-1&&strRow.indexOf("Grade ")!=-1)
           itmp-=2;
       else if(strRow.indexOf("School ")==-1&&strRow.indexOf("Grade ")==-1)
           itmp-=1;
       iDelClassorGradeorSchool=iLineNum;
       strList.clear();
       strList=strRow.split(" ");
       strList.removeOne(item->text());
       spleContent="*"+strRow+"*";
       //QMessageBox::information(0,0,"** "+spleContent);
       strAll=strList.join(" ");
       //QMessageBox::information(0,0,QString::number(itmp));
       strListAll.replace(iDelClassorGradeorSchool,strAll);
       sActive="replace,aCouple";
       sChanged="+"+strAll+"+";
       //QMessageBox::information(0,0,"++ "+sChanged);
       iRevokeActLine=QString::number(itmp);
       strAll=strListAll.join("\n");
       file.setFileName(QCoreApplication::applicationDirPath()+"/1.txt");

       file.open(QIODevice::WriteOnly|QIODevice::Text);
       QTextStream out(&file);
       out<<strAll;
       if(item->parent()->rowCount()>1)
            WriteActive(sChanged,sActive,iRevokeActLine,"{"+QCoreApplication::applicationDirPath()+"/1.txt}",spleContent,"true");
       else if(item->parent()->rowCount()==1)
            WriteActive("+"+item->parent()->parent()->parent()->text()+"School "+item->parent()->parent()->text()+"Grade "+"+",sActive,iRevokeActLine,"{"+QCoreApplication::applicationDirPath()+"/1.txt}",spleContent,"true");
       strAll="";
       iDelCount++;
       file.close();
       //QMessageBox::information(0,0,0,0);
       file.setFileName(QCoreApplication::applicationDirPath()+"/a.txt");
       file.open(QIODevice::ReadOnly|QIODevice::Text);
       QTextStream in(&file);
       strAll=in.readAll();
       strList=strAll.split("\n");
       strRow=item->parent()->parent()->parent()->text()+"School "+item->parent()->parent()->text()+"Grade "+item->parent()->text()+" "+item->text();
       //1024**************************************************************************************************8
       //QMessageBox::information(0,0,strRow);
       //a文件的学员名字和1文件的学员名字不一样，一个是“左键双击添加学生”，一个是“点击修改”
       /*for(int k=0;k<strList.count();k++)
       {
           if(strList.at(k).contains(strRow))
           {
               QMessageBox::information(0,0,strRow);
               iLineNum=k;
               break;
           }
       }*/
       sActive="Insert,aCouple";
       spleContent="*"+strList[itmp]+"*";
       sChanged="+"+strList[itmp]+"+";
       iRevokeActLine=QString::number(itmp);
       strList.removeAt(itmp);
       //spleContent=strList.at(iLineNum);
       //ireVoke=iLineNum;
       //sActive="RemoveAt";
       //iRevokeActLine=1;
       strAll=strList.join("\n");
       file.close();
       file.setFileName(QCoreApplication::applicationDirPath()+"/a.txt");
       file.open(QIODevice::WriteOnly|QIODevice::Text);
       QTextStream outa(&file);
       WriteActive(sChanged,sActive,iRevokeActLine,"{"+QCoreApplication::applicationDirPath()+"/a.txt}",spleContent,"true");
       outa<<strAll;

       file.close();
       if(item->parent()->rowCount()<2)
       {
           file.setFileName(QCoreApplication::applicationDirPath()+"/1.txt");
           file.open(QIODevice::ReadOnly|QIODevice::Text);
           QTextStream inDelClass(&file);
           strAll=inDelClass.readAll();
           strList.clear();
           strList=strAll.split("\n");
           if((strList[iDelClassorGradeorSchool].indexOf("School ")!=-1)&&(strList[iDelClassorGradeorSchool].indexOf("Grade ")!=-1))
               strList[iDelClassorGradeorSchool].replace(strList.at(iDelClassorGradeorSchool),item->parent()->parent()->parent()->text()+"School "+item->parent()->parent()->text()+"Grade ");
           else if((strList[iDelClassorGradeorSchool].indexOf("School ")==-1)&&(strList[iDelClassorGradeorSchool].indexOf("Grade ")!=-1))
               strList.removeAt(iDelClassorGradeorSchool);
           else
               strList.removeAt(iDelClassorGradeorSchool);
           strAll=strList.join("\n");
           file.setFileName(QCoreApplication::applicationDirPath()+"/1.txt");
           file.open(QIODevice::WriteOnly|QIODevice::Text);
           QTextStream outDelClass(&file);
           outDelClass<<strAll.trimmed();
           file.close();

       }
   }
   if(lmIdx.isValid()&&lmIdx.data(Qt::UserRole+1)=="年届")
   {
       item=model->itemFromIndex(lmIdx);
       if(item->child(0,0)->text()=="")
       {//QMessageBox::information(0,0,item->child(0,0)->text(),0);
          strFind=item->parent()->text()+"School ";
          for(int i=0;i<strListAll.count();i++)
          {
             iResultsgc=strListAll[i].indexOf(strFind);
             if(iResultsgc!=-1)
             {
                iLineNum=i;
                break;
             }
         }
         for(int j=iLineNum;j<strListAll.count();j++)
         {
             iResultname=strListAll[j].indexOf(item->text());
             if(iResultname!=-1)
             {
                  iLineNum=j;
                  strRow=strListAll[iLineNum];
                  break;
             }
        }
        // QMessageBox::information(0,0,QString::number(iLineNum));
         file.setFileName(QCoreApplication::applicationDirPath()+"/1.txt");
         file.open(QIODevice::ReadOnly|QIODevice::Text);
         QTextStream inGrade(&file);
         strAll=inGrade.readAll();
         strListAll=strAll.split("\n");
         strListAll[iLineNum]=item->parent()->text()+"School ";
         strAll=strListAll.join("\n");
         file.close();
         file.setFileName(QCoreApplication::applicationDirPath()+"/1.txt");
         file.open(QIODevice::WriteOnly|QIODevice::Text);
         QTextStream outGrade(&file);

         outGrade<<strAll.trimmed();
         file.close();
       }
       }
    model->clear();
       //tabmodel->clear();
    showInfo(model,treeview);
       //showTableInfo(model,tabmodel,table,treeview);
}


void MainWindow::setColor(QString str,QStatusBar* stateBar)
{
    stateBar=this->statusBar();
    labState=new QLabel(str);
    QPalette palette;
    palette.setColor(QPalette::BrightText,Qt::red);
    labState->setPalette(palette);
    labState->setForegroundRole(QPalette::HighlightedText);
    QFont sFont;
    sFont.setBold(true);
    //labState->setStyleSheet("color:#00ff00");
    labState->setFont(sFont);
    stateBar->addWidget(labState);
}
QString MainWindow::FindAllItem(QStandardItem* CurrentItem)
{
    QFile swtmp;
    QString str="";
    swtmp.setFileName((QCoreApplication::applicationDirPath()+"/1.txt"));
    swtmp.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream out(&swtmp);
    for(int i=0;i<CurrentItem->rowCount();i++)
    {
        for(int j=0;j<CurrentItem->columnCount();j++)
        {
            QStandardItem* tmp=CurrentItem->child(i,j);
            out.setCodec("GBK");

            str+=tmp->text()+" ";
            FindAllItem(tmp);
        }

    }
    out<<str;
    return "";
}
void MainWindow::showTableInfo(QStandardItemModel* model, QStandardItemModel* tabmodel,TtableWidget* TableValue,TtreeWidget* treeview)
{
    //QMessageBox::information(0,0,0,0);
    SendButton->setEnabled(false);
    AnlaxityManjor->setEnabled(false);
    SendSigle=false;
     QStringList strList;
     QString sLineStr="";
     QString strStudent="";
     QString strClass="";
     QString strGrade="";
     QString strSchool="";
     QStringList strListFinal;
     QString tmp="";
     QString str="";
     QStandardItem* ColumnItem;
     QStandardItem* tStandardItem=model->itemFromIndex(lmIdx);
     QPieSlice* slice;
     QString sBestSubject="";
     QString sLowSubject="";
     int iTemp=0;

     //PieScore=new QPieSeries();
     QStandardItem* tmpItem=new QStandardItem();
     tmpItem=model->itemFromIndex(lmIdx);
     if(tmpItem->data(Qt::UserRole+1).toString()=="年届")
     {
         auto* havevalue=tmpItem->parent()->parent();
         if(havevalue)
         {
             if(tmpItem->parent()->parent()->text()=="**")
             {
                 ChooseClassOrGrade->addItem(tmpItem->text());
                 sSearchGrade=tmpItem->parent()->text()+"School "+tmpItem->text()+"Grade ";//年级排名
                 bSearchGrade=true;
                 //SendButton->setEnabled(true);
             }
         }
     }
     else if(tmpItem->data(Qt::UserRole+1).toString()=="班级")
     {
         auto* havevalue=tmpItem->parent()->parent()->parent();
         if(havevalue)
         {
             if(tmpItem->parent()->parent()->parent()->text()=="**")
             {
                 ChooseClassOrGrade->addItem(tmpItem->text());
                 sSearchClass=tmpItem->parent()->parent()->text()+"School "+tmpItem->parent()->text()+"Grade "+tmpItem->text();//班级
                 bSearchClass=true;
                 SendButton->setEnabled(true);
             }
         }

     }
     ChooseClassOrGrade->setCurrentIndex(ChooseClassOrGrade->count()-1);
     if(lmIdx.data(Qt::UserRole+1)=="学生")
     {
         strSchool=tStandardItem->parent()->parent()->parent()->text();
         strGrade=tStandardItem->parent()->parent()->text();
         strClass=tStandardItem->parent()->text();
         strStudent=tStandardItem->text();
         SendButton->setEnabled(true);
         AnlaxityManjor->setEnabled(true);
         SendSigle=true;
     }
     else if(lmIdx.data(Qt::UserRole+1)=="班级")
     {
         strSchool=tStandardItem->parent()->parent()->text();

         strGrade=tStandardItem->parent()->text();
         strClass=tStandardItem->text();
         SendButton->setEnabled(true);
         //strStudent=tStandardItem->text();
     }
     tabmodel->clear();
     tabmodel->setHorizontalHeaderLabels({"姓名","班级","数学","英语","语文","物理","化学","生物","历史","政治","地理","总分","文理科","考试日期"});
     for(int i=0;i<tabmodel->columnCount()-1;i++)
         table->setColumnWidth(i,60);
     if(lmIdx.data(Qt::UserRole+1)=="学生")
     {
         table->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
         QFile file;
         file.setFileName(QCoreApplication::applicationDirPath()+"/a.txt");
         file.open(QIODevice::Text|QIODevice::ReadOnly);
         QTextStream in(&file);
         while(!in.atEnd())
         {
             sLineStr=in.readLine();
             strList=sLineStr.split(" ");
             if(strList.size()!=15)
             {
                 QMessageBox::information(0,"成绩单格式不正确","成绩单格式不正确，检查成绩单是否格式排列不符合格式 !!!!!!!!!!!!!!   "+sLineStr);
                 return;
             }
             tmp=sLineStr;
             strListFinal=sLineStr.split(" ");
             sLineStr="";
             for(int i=0;i<4;i++)
             sLineStr+=strList[i]+" ";

             if(sLineStr==strSchool+"School "+strGrade+"Grade "+strClass+" "+strStudent+" ")
             {
                 str=tmp;
                 int nn=0;
                 for(int j=0;j<13;j++)//14
                 {
                     if(j==0)
                     {
                         tmp=strListFinal.at(nn+3);
                         if(tmp.lastIndexOf("School")!=-1)
                         tmp=tmp.mid(0,tmp.lastIndexOf("School"));
                         if(tmp.lastIndexOf("Grade")!=-1)
                         tmp=tmp.mid(0,tmp.lastIndexOf("Grade"));
                         ColumnItem=new QStandardItem(tmp);
                         ColumnItem->setTextAlignment(Qt::AlignCenter);
                         tabmodel->setItem(0,j,ColumnItem);
                     }
                     else if(j>1)
                     {
                         if(nn<=12)
                         {
                             tmp=strListFinal.at(2+nn);
                             if(tmp.lastIndexOf("School")!=-1)
                             tmp=tmp.mid(0,tmp.lastIndexOf("School"));
                             if(tmp.lastIndexOf("Grade")!=-1)
                             tmp=tmp.mid(0,tmp.lastIndexOf("Grade"));
                             ColumnItem=new QStandardItem(tmp);
                             ColumnItem->setTextAlignment(Qt::AlignCenter);
                             tabmodel->setItem(0,j,ColumnItem);
                         }
                         else if(nn==12)
                         {
                             tmp=strListFinal.at(n+1);
                             if(tmp.lastIndexOf("School")!=-1)
                             tmp=tmp.mid(0,tmp.lastIndexOf("School"));
                             if(tmp.lastIndexOf("Grade")!=-1)
                             tmp=tmp.mid(0,tmp.lastIndexOf("Grade"));
                             ColumnItem=new QStandardItem(tmp);
                             ColumnItem->setTextAlignment(Qt::AlignCenter);
                             tabmodel->setItem(0,j,ColumnItem);
                         }

                    }
                    else if(j==1)
                    {
                         tmp=strListFinal.at(1+nn);
                         if(tmp.lastIndexOf("School")!=-1)
                         tmp=tmp.mid(0,tmp.lastIndexOf("School"));
                         if(tmp.lastIndexOf("Grade")!=-1)
                         tmp=tmp.mid(0,tmp.lastIndexOf("Grade"));
                         ColumnItem=new QStandardItem(tmp);
                         ColumnItem->setTextAlignment(Qt::AlignCenter);
                         tabmodel->setItem(0,j,ColumnItem);
                    }
                    nn++;

           }
           addTableStu(file,str,sLineStr,strList,tmp,strListFinal,strSchool,strGrade,strClass,strStudent,ColumnItem);
           InsertButton->setVisible(tabmodel->rowCount()>0 ? true : false);
               //   bool bShowButton=(tabmodel->rowCount()>0 ) ? true : false;
                 // if(bShowButton)
                   //   InsertButton->setVisible(false);
              sLineStr="";
              strList.clear();
              strListFinal.clear();
              //InsertButton->setVisible(tabmodel->rowCount()>0 ? false : true);
          //({"姓名","班级","数学","英语","语文","物理","化学","生物","历史","政治","地理","总分","文理科"});

          QStringList strlisttmp;
          strlisttmp.clear();
          strlisttmp=str.split(" ");
          str="";
          ScoreView->setTransform(QTransform().scale(1,1));
          QList<QAbstractSeries*>oldseries=ScoreChart->series();
          for(QAbstractSeries* tmp:oldseries)
          {
              ScoreChart->removeSeries(tmp);//*****要删除旧图序列
              delete tmp;
          }
          QList<QAbstractAxis*>oldAxis=ScoreChart->axes();
          for(QAbstractAxis* tmp:oldAxis)
          {
              ScoreChart->removeAxis(tmp);//*****要删除旧坐标系
              delete tmp;
          }
          ScoreChart->setAnimationOptions(QChart::NoAnimation);
          //delete ScoreView;

          PieScore=new QPieSeries();

          for(int i=2;i<5;i++)
          {
              tmp=tabmodel->headerData(i,Qt::Horizontal).toString();
              QString strtemp=tmp+":"+strlisttmp[i+2];
              //QMessageBox::information(0,0,strtemp);
              iTemp+=strlisttmp[i+2].toInt();
              slice=new QPieSlice();
              slice=PieScore->append(tmp,strlisttmp[i+2].toInt());
              slice->setLabel(strtemp);
              slice->setLabelVisible(true);
              slice->setLabelColor(Qt::red);
              slice->setLabelPosition(QPieSlice::LabelOutside);
              slice->setBorderColor(Qt::green);
              slice->setBorderWidth(1);
              int r=255;
              int g=100;
              int b=50;
              r=qBound(0,r+i*55,255);
              g=qBound(0,g+i*22,255);
              b=qBound(0,b+i*0,255);
              QColor color(r,g,b);
              slice->setColor(color);
              //QMessageBox::information(0,0,0,0);
              connect(slice,&QPieSlice::clicked,this,&MainWindow::ClickSlice);
          }
          if(strlisttmp[14]=="文科")
          {
              for(int j=8;j<11;j++)
              {
                  tmp=tabmodel->headerData(j,Qt::Horizontal).toString();
                  QString strtemp=tmp+":"+strlisttmp[j+2];
                  iTemp+=strlisttmp[j+2].toInt();
                  slice=new QPieSlice();
                  slice=PieScore->append(tmp,strlisttmp[j+2].toInt());
                  slice->setLabel(strtemp);
                  slice->setLabelVisible(true);
                  slice->setLabelColor(Qt::blue);
                  slice->setLabelPosition(QPieSlice::LabelOutside);
                  slice->setBorderColor(Qt::green);
                  slice->setBorderWidth(1);
                  slice->setColor(Qt::green+j*500);
                  int r=50;
                  int g=255;
                  int b=100;
                  r=qBound(0,r+j*22,255);
                  g=qBound(0,g+j*55,255);
                  b=qBound(0,b+j*0,255);
                  QColor color(r,g,b);
                  slice->setColor(color);
                  connect(slice,&QPieSlice::clicked,this,&MainWindow::ClickSlice);
              }
          }
          else if(strlisttmp[14]=="理科")
          {
              for(int j=5;j<8;j++)
              {
                  tmp=tabmodel->headerData(j,Qt::Horizontal).toString();
                  QString strtemp=tmp+":"+strlisttmp[j+2];
                  iTemp+=strlisttmp[j+2].toInt();
                  slice=new QPieSlice();
                  slice=PieScore->append(tmp,strlisttmp[j+2].toInt());
                  slice->setLabel(strtemp);
                  slice->setLabelVisible(true);
                  slice->setLabelColor(Qt::blue);
                  slice->setLabelPosition(QPieSlice::LabelOutside);
                  slice->setBorderColor(Qt::green);
                  slice->setBorderWidth(1);
                  int r=100;
                  int g=50;
                  int b=255;
                  r=qBound(0,r+j*44,255);
                  g=qBound(0,g+j*22,255);
                  b=qBound(0,b+j*11,255);
                  QColor color(r,g,b);
                  slice->setColor(color);
                  connect(slice,&QPieSlice::clicked,this,&MainWindow::ClickSlice);
              }
          }
          double Bestdvalue=0.00;
          QString BestKey="";
          double Lowdvalue=0.00;
          QString LowKey="";
          for(QPieSlice* slicetmp: PieScore->slices())
          {
              if(slicetmp->value()>Bestdvalue)
              {
                  Bestdvalue=slicetmp->value();
                  BestKey=slicetmp->label();
                  sBestSub=BestKey;
              }
          }
          for(QPieSlice* slicetmp: PieScore->slices())
          {
              if(Lowdvalue==0.00)
                  Lowdvalue=slicetmp->value();
              if(slicetmp->value()<Lowdvalue)
              {
                  LowKey=slicetmp->label();
                  Lowdvalue=slicetmp->value();
                  sLowSub=LowKey;
              }
          }
          sBestSubject=BestKey+","+Bestdvalue;
          sBest=sBestSubject;
          sLowSubject=LowKey+","+Lowdvalue;
          sLow=sLowSubject;

          PieScore->setPieSize(.6);
          PieScore->setHorizontalPosition(0.5);
          ScoreChart->addSeries(PieScore);
          ScoreChart->setTitle(strStudent+"的成绩");
          //ScoreView->viewport()->update();
          QStandardItem* Item=new QStandardItem(QString::number(iTemp));
          Item->setTextAlignment(Qt::AlignCenter);
          Item->setFont(QFont("宋体",11,QFont::Bold));
          Item->setForeground(Qt::green);
          Item->setData(QColor(150,45,22),Qt::BackgroundColorRole);
          tabmodel->setItem(0,11,Item);
         file.close();
        }
             //******************************************************************************************************************************


    }

}
     else if(lmIdx.data(Qt::UserRole+1).toString()=="班级")
     {

         if(model->itemFromIndex(lmIdx)->toolTip()=="现在建立班级吧")
             return;
         QFile file;
         QString str;
         file.setFileName(QCoreApplication::applicationDirPath()+"/a.txt");
         file.open(QIODevice::Text|QIODevice::ReadOnly);
         QTextStream in(&file);
         int32_t iCount=0;
         QString Level720_900="",level540_719="",level360_539="",level180_359="",level179_Low="";
         QVector<QString>Level;
         int S=0,A=0,B=0,C=0,D=0;
         while(!in.atEnd())
         {
             sLineStr=in.readLine();
             strList=sLineStr.split(" ");
             strListFinal=sLineStr.split(" ");
             if(strList.size()!=15)
             {
                 QMessageBox::information(0,"成绩单格式不正确","成绩单格式不正确，检查成绩单是否格式排列不符合格式    "+sLineStr);
                 return;
             }
             sLineStr="";
             for(int i=0;i<3;i++)
                 sLineStr+=strList[i]+" ";
             if(sLineStr==strSchool+"School "+strGrade+"Grade "+strClass+" ")
             {
                 int kk=0;
                 for(int j=0;j<14;j++)
                 {
                     if(j==0)
                     {
                         tmp=strListFinal.at(kk+3);
                         if(tmp.lastIndexOf("School")!=-1)
                         tmp=tmp.mid(0,tmp.lastIndexOf("School"));
                         if(tmp.lastIndexOf("Grade")!=-1)
                         tmp=tmp.mid(0,tmp.lastIndexOf("Grade"));
                         ColumnItem=new QStandardItem(tmp);
                         ColumnItem->setTextAlignment(Qt::AlignCenter);
                         tabmodel->setItem(iCount,j,ColumnItem); //设置第一行（icount），j列的项值，取姓名
                     }
                     else if(j==2)
                     {
                         tmp=strListFinal.at(j);
                         str=tmp;
                         if(tmp.lastIndexOf("School")!=-1)
                         tmp=tmp.mid(0,tmp.lastIndexOf("School"));
                         if(tmp.lastIndexOf("Grade")!=-1)
                         tmp=tmp.mid(0,tmp.lastIndexOf("Grade"));
                         ColumnItem=new QStandardItem(tmp);
                         ColumnItem->setTextAlignment(Qt::AlignCenter);
                         tabmodel->setItem(iCount,j-1,ColumnItem);//j==2控制取班级
                     }
                     else if(j==13)
                     {
                         ColumnItem=new QStandardItem(QString::number(iTemp));
                         ColumnItem->setTextAlignment(Qt::AlignCenter);
                         tabmodel->setItem(iCount,j-2,ColumnItem);//j=13取总分
                         tmp=strListFinal.at(14);
                         ColumnItem=new QStandardItem(tmp);
                         ColumnItem->setTextAlignment(Qt::AlignCenter);
                         tabmodel->setItem(iCount,12,ColumnItem);//
                         for(int i=0;i<5;i++)
                             Level.push_back(" ");
                         if(iTemp>=720)
                         {
                             S++;
                             Level720_900="720分以上:"+QString::number(S);
                             Level[0]=Level720_900;
                         }
                         else if(iTemp>=540&&iTemp<=719)
                         {
                             A++;
                             level540_719="540分以上:"+QString::number(A);
                             Level[1]=level540_719;
                         }
                         else if(iTemp>=360&&iTemp<=539)
                         {
                             B++;
                             level360_539="360分以上:"+QString::number(B);
                             Level[2]=level360_539;
                         }
                         else if(iTemp>=180&&iTemp<=359)
                         {
                             C++;
                             level180_359="180分以上:"+QString::number(C);
                             Level[3]=level180_359;
                         }
                         else if(iTemp<=179)
                         {
                             D++;
                             level179_Low="180分以下:"+QString::number(D);
                             Level[4]=level179_Low;
                         }
                     }
                     else if(j>=4&&j<=12)
                     {
                         tmp=strListFinal.at(j);
                         ColumnItem=new QStandardItem(tmp);
                         ColumnItem->setTextAlignment(Qt::AlignCenter);
                         tabmodel->setItem(iCount,j-2,ColumnItem);
                         if(j>=4&&j<7)
                             iTemp+=strListFinal.at(j).toInt();
                         if(strListFinal.at(14)=="文科")
                         {
                            if(j>=7&&j<=9)
                             iTemp+=strListFinal.at(j).toInt();
                         }
                         else if(strListFinal.at(14)=="理科")
                         {
                             if(j>=10&&j<=12)
                             iTemp+=strListFinal.at(j).toInt();
                         }
                       }

                 }
                iTemp=0;
                iCount++;
             }
         }
         file.close();
         QStringList strlisttmp;
         strlisttmp.clear();
         strlisttmp=str.split(" ");
         ScoreView->setTransform(QTransform().scale(1,1));
         QList<QAbstractSeries*>oldseries=ScoreChart->series();
         for(QAbstractSeries* tmp:oldseries)
         {
             ScoreChart->removeSeries(tmp);//*****要删除旧图序列
             delete tmp;
         }
         QList<QAbstractAxis*>oldAxis=ScoreChart->axes();
         for(QAbstractAxis* tmp:oldAxis)
         {
             ScoreChart->removeAxis(tmp);//*****要删除旧坐标系
             delete tmp;
         }
         ScoreChart->setAnimationOptions(QChart::NoAnimation);
         //delete ScoreView;
         PieScore=new QPieSeries();
         for(int i=0;i<5;i++)
         {
             slice=new QPieSlice();
             slice=PieScore->append(Level[i],Level[i].mid(0,3).toInt());
             slice->setLabel(Level[i]);
             slice->setLabelVisible(true);
             slice->setLabelColor(Qt::blue);
             slice->setLabelPosition(QPieSlice::LabelOutside);
             slice->setBorderColor(Qt::green);
             slice->setBorderWidth(1);
             int r=100;
             int g=50;
             int b=255;
             r=qBound(0,r+i*44,255);
             g=qBound(0,g+i*22,255);
             b=qBound(0,b+i*11,255);
             QColor color(r,g,b);
             slice->setColor(color);
             connect(slice,&QPieSlice::clicked,this,&MainWindow::CLickClassSlice);
         }
         PieScore->setPieSize(.6);
         PieScore->setHorizontalPosition(0.5);
         //QMessageBox::information(0,0,str);
         ScoreChart->setTitle(str+"的成绩分布");
         ScoreView->resize(550,300);
         //ScoreView->show();***************弹出状图窗口
         ScoreLayout=new QHBoxLayout(tform);
         ScoreLayout->addWidget(ScoreView);
         StudentPieContainers->setFixedSize(552,302);
         ScoreChart->addSeries(PieScore);
         SendButton->setEnabled(false);
     }

}
void MainWindow::showInfo(QStandardItemModel* model,TtreeWidget* TreeValue)
{
    //mIdx=NULL;
    singleAdd=false;
    ireVoke=0;
    sActive="";
    iRevokeActLine="";
    RevokeFile="";
    spleContent="";
    sChanged="";
    aCouple="";
    bStudentGreen=false;
    itemSchool=NULL;
    itemGrade=NULL;
    itemClass=NULL;
    itemStudent=NULL;
    NewAdditemSchool=nullptr;
    NewAdditemGrade=nullptr;
    NewAdditemClass=nullptr;
    NewAdditemStudent=nullptr;
    //QMessageBox::information(0,0,"0");
    StudentVector.clear();
    itemRoot=nullptr;
    bAdditemClass=false;
    bAdditemGrade=false;
    bAdditemSchool=false;
    bAdditemRoot=false;
    labState=NULL;
    stateBar=NULL;
    strFilename="";
    strFList.clear();
    i=0;
    j=0;
    k=0;
    l=0;n=0;
    bClickStu=false;
    bClickClass=false;
    bClickGrade=false;
    bClickSchool=false;
    bAddSGCS=false;
    bAddStu=false;
    bNotSchool=false;
    bNotGrade=false;
    sSearchClass="";
    sSearchGrade="";
    bSearchGrade=false;
    bSearchClass=false;
    Reditem.clear();
    bStudent=false;
    isOpenRow.clear();

    //QMessageBox::information(0,0,0,0);
    TreeValue->reset();
    TreeValue->viewport()->update();
    itemRoot=new QStandardItem("**");
    itemRoot->setData("根目录",Qt::UserRole+1);
    model->appendRow(itemRoot);

    QFile file;
    file.setFileName(QCoreApplication::applicationDirPath()+"/revokelog.xml");
    file.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream inxml(&file);
    QString strRow="";
    while (!inxml.atEnd())
        strRow=inxml.readLine();
    if(strRow.trimmed().isEmpty())
        resave->setEnabled(false);
    else
        resave->setEnabled(true);
    file.close();

    QFile frtmp;
    frtmp.setFileName((QCoreApplication::applicationDirPath()+"/1.txt"));
    frtmp.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream in(&frtmp);
    in.setCodec("GBK");
    QStandardItem* School=new QStandardItem();
    QStandardItem* Grade=new QStandardItem();
    QStandardItem* Class=new QStandardItem();
    QStandardItem* Student=new QStandardItem();
    LookAtClass="";
    LookAtGrade="";
    LookAtSchool="";
    MatheLabel=new QLabel();
    EnglishLabel=new QLabel();
    ChineseLabel=new QLabel();
    PhisyLabel=new QLabel();
    ChamestryLabel=new QLabel();
    HistoryLabel=new QLabel();
    PoliticsLabel=new QLabel();
    GObalLabel=new QLabel();
    SumLabel=new QLabel();

    EditButton->setHidden(false);
    InsertButton->setHidden(false);
    SaveButton->setHidden(true);
    while(!in.atEnd())
    {

        QString strtmp=in.readLine();
        QString tmpStr="";
        QStringList strList=strtmp.split(" ");

        if(strtmp.indexOf("School")!=-1)
        {
            tmpStr=strList.at(0);
            tmpStr.remove("School");
            School=new QStandardItem(tmpStr);
            School->setData("学校",Qt::UserRole+1);
            itemRoot->appendRow(School);
            if(strtmp.indexOf("Grade")!=-1)
            {
                tmpStr=strList.at(1);
                tmpStr.remove("Grade");
                Grade=new QStandardItem(tmpStr);
                Grade->setData("年届",Qt::UserRole+1);
                School->appendRow(Grade);
                Class=new QStandardItem(strList.at(2));
                Class->setData("班级",Qt::UserRole+1);
                Grade->appendRow(Class);
                for(int i=3;i<strList.count();i++)
                {
                    Student=new QStandardItem(strList.at(i));
                    Student->setData("学生",Qt::UserRole+1);
                    Class->appendRow(Student);
                }
            }
        }
        if(strtmp.indexOf("Grade")!=-1&&strtmp.indexOf("School")==-1)/**/
        {
            tmpStr=strList.at(0);
            tmpStr.remove("Grade");
            Grade=new QStandardItem(tmpStr);
            Grade->setData("年届",Qt::UserRole+1);
            School->appendRow(Grade);
            Class=new QStandardItem(strList.at(1));
            Class->setData("班级",Qt::UserRole+1);
            Grade->appendRow(Class);
            for(int i=2;i<strList.count();i++)
            {
                Student=new QStandardItem(strList.at(i));
                Student->setData("学生",Qt::UserRole+1);
                Class->appendRow(Student);
            }
        }
        if(strtmp.indexOf("Grade")==-1&&strtmp.indexOf("School")==-1)
        {
            Class=new QStandardItem(strList.at(0));
            Class->setData("班级",Qt::UserRole+1);
            Grade->appendRow(Class);
            for(int i=1;i<strList.count();i++)
            {
                 Student=new QStandardItem(strList.at(i));
                 Student->setData("学生",Qt::UserRole+1);
                 Class->appendRow(Student);
            }
        }
    }
    frtmp.close();
    treeview->expandAll();
    treeview->setEnabled(true);
    //QString sSeparator="*************************************************************************************";
    stateBar=this->stateBar;
    treeview->viewport()->installEventFilter(this);
    ScoreChampion->setFixedHeight(280);
    //ScoreView->setFixedHeight()
    /************************************************************************************以后要实现的啊
    table->viewport()->installEventFilter(this);
    */
    return;
}
void test()
{
    /*for(int i=0;i<itemRoot->rowCount();i++)
    {
        if(itemRoot->child(i,0)!=nullptr)
            iSchool.push_back(iTemandKey{itemRoot->child(i,0),i});
    }
    for(int i=0;i<iSchool.count();i++)
        for(int j=0;j<iSchool[i].item->rowCount();j++)
            if(iSchool[i].item->child(j,0)!=nullptr)
               iGrade.push_back(iTemandKey{iSchool[i].item->child(j,0),i});

    for(int i=0;i<iGrade.count();i++)
        for(int j=0;j<iGrade[i].item->rowCount();j++)
            if(iGrade[i].item->child(j,0)!=nullptr)
               iClass.push_back(iTemandKey{iGrade[i].item->child(j,0),i});

    for(int m=0;m<iClass.count();m++)
        for(int j=0;j<iClass[m].item->rowCount();j++)
        {
            if(iClass[m].item->child(j,0)!=nullptr)
               iStudent.push_back(iTemandKey{iClass[m].item->child(j,0),m});
        }*/
}
void MainWindow::middleFunc()
{
    emit NotUseful(model,tabmodel,table,treeview);
}
void MainWindow::btnInsertData(QStandardItemModel* model,QStandardItemModel* tabmodel,TtableWidget* TableValue,TtreeWidget* Treeview,QModelIndex lmIdx)
{

    bisInsert=true;
    QList<QStandardItem*> rowItem;
    QString strAll="",strName="";
    QStringList strList;
    int iName=0;
    QStandardItem* itemTree;
    if(lmIdx.row()==-1)
        lmIdx=rmIdx;
    if(treeview->currentIndex().row()==-1)
        return;
    if(lmIdx.data(Qt::UserRole+1)=="学生")
    tabmodel->clear();
    tabmodel->setHorizontalHeaderLabels({"姓名","班级","数学","英语","语文","物理","化学","生物","历史","政治","地理","总分","文理科""考试日期"});
    itemTree=nullptr;
    itemTree=model->itemFromIndex(lmIdx);
    strName=itemTree->parent()->parent()->parent()->text()+"School "+itemTree->parent()->parent()->text()+"Grade "+itemTree->parent()->text();
    QFile file;
    file.setFileName(QCoreApplication::applicationDirPath()+"/a.txt");
    file.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream in(&file);
    strAll=in.readAll();
    strList=strAll.split("\n");
    for(int32_t i=0;i<strList.count();i++)
    {
        if(strList.at(i).split(" ").size()!=15)
        {
            QMessageBox::information(0,"成绩单格式不正确","成绩单格式不正确，检查成绩单是否格式排列不符合格式 insertdata   "+strList.at(i));
            return;
        }
        if(strList.at(i).indexOf(strName)==0)
            iName++;
    }
    if(itemTree->parent()->rowCount()<=iName)
    {
        QMessageBox::information(0,"插入学生成绩","先添加学生名字");
        return;
    }
    for(int i=0;i<tabmodel->columnCount()-1;i++)
        table->setColumnWidth(i,60);
    if(rmIdx.data(Qt::UserRole+1).toString()=="学生"||lmIdx.data(Qt::UserRole+1).toString()=="学生")
    {
        //strName=model->itemFromIndex(lmIdx)->text();
        for(int i=0;i<14;i++)
        {
           if(i==0)
              rowItem<<new QStandardItem("左键双击添加学生");
            else
              rowItem<<new QStandardItem("点击修改");
        }
        tabmodel->appendRow(rowItem);
        InsertButton->setHidden(true);
        EditButton->setHidden(true);
        SaveButton->setHidden(false);

         //SaveTable(model,tabmodel,TableValue,Treeview,lmIdx);

    }
}
void MainWindow::btnEditData(QStandardItemModel* model,QStandardItemModel* tabmodel,TtableWidget* TableValue,TtreeWidget* Treeview,QModelIndex lmIdx)
{
    //QMessageBox::information(0,0,"编辑");
    if(tabmodel->rowCount()<=0)
        return;
    bisEdit=true;
    QList<QStandardItem*> rowItem;
    QModelIndex CurrentItemIndex;
    QStandardItem* CurrentItem;
    QString strName="";
    if(treeview->currentIndex().row()==-1)
        return;
    if(lmIdx.data(Qt::UserRole+1).toString()=="学生")
    {
        for(int w=0;w<11;w++)
        {

            CurrentItemIndex=tabmodel->index(0,w);
            CurrentItem=tabmodel->itemFromIndex(CurrentItemIndex);
            TableValue->edit(CurrentItemIndex);
            CurrentItem->setBackground(QColor(255,43,82));
        }

        InsertButton->setHidden(true);
        EditButton->setHidden(true);
        SaveButton->setHidden(false);
         //SaveTable(model,tabmodel,TableValue,Treeview,lmIdx);
    }
}
//void MainWindow::IrevokemiddleFunc()
//{
//    emit NotUsefulReSave(sChanged,sActive,iRevokeActLine,RevokeFile,spleContent,aCouple);//
//}
void MainWindow::InsertmiddleFunc()
{
    emit NotUsefulInsertData(model,tabmodel,table,treeview,lmIdx);
}

void MainWindow::EditmiddleFunc()
{
    emit NotUsefulEditData(model,tabmodel,table,treeview,lmIdx);
}
void MainWindow::SaveTable(QStandardItemModel* model,QStandardItemModel* tabmodel,TtableWidget* TableValue,TtreeWidget* Treeview,QModelIndex lmIdx)
{
    QStringList strList;
    QString strRow="";
    QString strAll="";
    QString stmpListName="";
    QString stmpListClass="";
    QString sLocked="";
    QStandardItem* StudentItem;
    int32_t iLineNum=0;
    int32_t iResult=-1;
    QStringList sListAll;
    QModelIndex CurrentItem;
    EditButton->setHidden(false);
    InsertButton->setHidden(false);
    SaveButton->setHidden(true);
    QStandardItem* modelItem;

    //QMessageBox::information(0,0,QString::number(treeview->currentIndex().row()));
    StudentItem=nullptr;

    QStringList sListText;
    QStringList tmpList;
    bool bisExist=false;
    if(bisInsert==true)
    {
        int32_t iFindNumber=0;int32_t iNotFindNumber=0;
        QString sFindLine="";
        modelItem=model->itemFromIndex(rmIdx);//************************************原来是lmIdx
        QFile file;
        file.setFileName(QCoreApplication::applicationDirPath()+"/a.txt");
        file.open(QIODevice::Text|QIODevice::ReadOnly);
        QTextStream in(&file);
        strAll=in.readAll();
        strList=strAll.split("\n");
        sFindLine+=modelItem->parent()->parent()->parent()->text()+"School ";
        sFindLine+=modelItem->parent()->parent()->text()+"Grade ";
        sFindLine+=modelItem->parent()->text()+" ";
        sLocked=sFindLine;
        sFindLine+=modelItem->parent()->child(modelItem->parent()->rowCount()-1,0)->text();
        for(int j=0;j<strList.count();j++)
        {
            //QMessageBox::information(0,0,QString::number(strList.at(j).split(" ").size()));
            if(strList.at(j).split(" ").size()!=15)
            {
                QMessageBox::information(0,"成绩单格式不正确","成绩单格式不正确，检查成绩单是否格式排列不符合格式    *********************"+strList.at(j));
                return;
            }
            iResult=strList[j].indexOf(sFindLine);
            if(iResult!=-1)
            {
                iFindNumber=j+1;
                bisExist=true;
                break;
            }
            iNotFindNumber++;
        }
        if(strList.count()==0)
            iFindNumber=0;
        if(bisExist==false)
            iFindNumber=iNotFindNumber+1;
        strRow=sFindLine;
        for(int i=0;i<12;i++)
        {
            CurrentItem =tabmodel->index(0,i);
            if(i==0)
                stmpListName=CurrentItem.data(Qt::DisplayRole).toString();
            if(i==1)
                stmpListClass=CurrentItem.data(Qt::DisplayRole).toString();
            strRow+=CurrentItem.data(Qt::DisplayRole).toString()+" ";
        }
        tmpList=strRow.split(" ");
        tmpList[2]=modelItem->parent()->text();
        tmpList[3]=stmpListName;
        strRow=tmpList.join(" ");
        // QMessageBox::information(0,0,strRow,0);
        for(int j=0;j<strList.count();j++)
        {
            if(strList.at(j).indexOf(sLocked)!=-1)
            {
                if(strList.at(j+1).indexOf(sLocked)==-1)
                 {
                     iLineNum=j+1;
                     break;
                 }
            }
        }
  //QMessageBox::information(0,0,0,0);
        strRow.replace(strRow.lastIndexOf(" "),"");
        file.close();

        file.setFileName(QCoreApplication::applicationDirPath()+"/a.txt");
        file.open(QIODevice::Text|QIODevice::WriteOnly);
        sListText=strAll.split("\n");
        spleContent="**";//插入成绩前它的数据本身就是空的
        strRow=strRow.trimmed();
        sListText.insert(iLineNum,strRow);
        sChanged="+"+strRow+"+";
        sActive="Insert成绩";
        iRevokeActLine=QString::number(iFindNumber);
        WriteActive(sChanged,sActive,iRevokeActLine,"{"+QCoreApplication::applicationDirPath()+"/a.txt}",spleContent,"false");
        strAll=sListText.join("\n");
        QTextStream out(&file);
        out<<strAll.trimmed();
        file.close();//
        bisInsert=false;
        singleAdd=false;
    }
    else if(bisEdit==true&&singleAdd==false)
    {
        rmIdx=lmIdx;
        StudentItem=model->itemFromIndex(rmIdx);//*
        QString strParentAll=StudentItem->parent()->parent()->parent()->text()+"School "+StudentItem->parent()->parent()->text()+"Grade "+StudentItem->parent()->text()+" "+StudentItem->text();
        QString strSchoolGradeClass="";StudentItem->parent()->parent()->parent()->text()+"School "+StudentItem->parent()->parent()->text()+"Grade "+StudentItem->parent()->text();
        QString strTmp="",str="";
        QStringList strListTmp;
        int32_t itmp1=0,itmp2=0;
        modelItem=model->itemFromIndex(rmIdx);
        QFile file;
        file.setFileName(QCoreApplication::applicationDirPath()+"/a.txt");
        file.open(QIODevice::Text|QIODevice::ReadOnly);
        QTextStream in(&file);
        strAll=in.readAll();
        strList=strAll.split("\n");
        QStringList sInsertList;
        sInsertList.append(modelItem->parent()->parent()->parent()->text()+"School");
        sInsertList.append(modelItem->parent()->parent()->text()+"Grade");

        for(int i=0;i<strList.count();i++)
        {
            if(strList.at(i).split(" ").size()!=15)
            {
                QMessageBox::information(0,"成绩单格式不正确","成绩单格式不正确，检查成绩单是否格式排列不符合格式    "+strList.at(i));
                return;
            }
            iResult=strList.at(i).indexOf(strParentAll);
            if(iResult!=-1)
            {
                iLineNum=i;
                spleContent="*"+strList[iLineNum]+"*";//修改前的数据行
                for(int i=0;i<13;i++)
                {
                    CurrentItem =tabmodel->index(0,i);
                    if(i==0)
                    {

                        stmpListName=CurrentItem.data(Qt::DisplayRole).toString();
                        QString strSchool="";
                        QString strGrade="";
                        QString strClass="";
                        strSchool=StudentItem->parent()->parent()->parent()->text()+"School ";
                        strGrade=StudentItem->parent()->parent()->text()+"Grade ";
                        strClass=StudentItem->parent()->text();
                        file.setFileName(QCoreApplication::applicationDirPath()+"/1.txt");
                        file.open(QIODevice::Text|QIODevice::ReadOnly);
                        QTextStream in(&file);
                        strTmp=in.readAll();
                        str=strTmp;
                        strListTmp=strTmp.split("\n");
                        itmp1=strTmp.indexOf(strSchool);

                        itmp1=strTmp.indexOf(strGrade,itmp1+1);

                        itmp1=strTmp.indexOf(strClass,itmp1+1);

                        itmp1=strTmp.indexOf(StudentItem->text(),itmp1+1);//63
                        if(strTmp[itmp1+StudentItem->text().length()]=="\n")
                            strTmp=strTmp.mid(itmp1,itmp1+StudentItem->text().length()-itmp1+1);
                        else if (strTmp[itmp1+StudentItem->text().length()]==" ")
                            strTmp=strTmp.mid(itmp1,itmp1+StudentItem->text().length()-itmp1+1);
                        strTmp=strTmp.trimmed();
                        str=str.replace(itmp1,strTmp.length(),stmpListName);
                        file.close();
                        file.setFileName(QCoreApplication::applicationDirPath()+"/1.txt");
                        file.open(QIODevice::Text|QIODevice::WriteOnly);
                        QTextStream out1(&file);
                        out1<<str.trimmed();
                        file.close();
                    }
                    if(i==1)
                        stmpListClass=CurrentItem.data(Qt::DisplayRole).toString();
                    sInsertList.append(CurrentItem.data(Qt::DisplayRole).toString());
                }
                sInsertList[2]=stmpListClass;
                sInsertList[3]=stmpListName;
                strRow=sInsertList.join(" ");
                sListAll=strAll.split("\n");
                strRow=strRow.trimmed();
                sListAll.replace(iLineNum, strRow);//********************************************
                sChanged="+"+strRow+"+";
                strAll=sListAll.join("\n");
                file.close();
                file.setFileName(QCoreApplication::applicationDirPath()+"/a.txt");
                file.open(QIODevice::Text|QIODevice::WriteOnly);
                QTextStream out(&file);
                out<<strAll.trimmed();
                file.close();
                break;
            }
        }
        bisEdit=false;
        sActive="Edit成绩";
        iRevokeActLine=QString::number(1);
        WriteActive(sChanged,sActive,iRevokeActLine,"{"+QCoreApplication::applicationDirPath()+"/a.txt}",spleContent,"false");

    }
    MainWindow::do_Save();
    tabmodel->clear();
    model->clear();
    showInfo(model,treeview);
}

void MainWindow::SavemiddleFunc()
{
    emit NotUsefulSaveData(model,tabmodel,table,treeview,lmIdx);
}
int32_t iResultLineNumber(QStandardItem* SearchItem)
{
    int iCount=0;
    QStandardItem* StartItem=nullptr;
    if(SearchItem->data(Qt::UserRole+1).toString()=="班级")
        StartItem=SearchItem->parent()->parent();
    else if(SearchItem->data(Qt::UserRole+1).toString()=="年届")
        StartItem=SearchItem->parent();
    else if(SearchItem->data(Qt::UserRole+1).toString()=="学校")
        StartItem=StartItem;
    for(int i=0;i<StartItem->rowCount();i++)
    {
        iCount++;
        if(StartItem->child(i,0)==SearchItem)
            break;
        iResultLineNumber(StartItem->child(i,0));
    }
    return  iCount;
}
void MainWindow::ClickSlice()
{

    QPieSlice* slice=qobject_cast<QPieSlice*>(sender());

    //int IdxSlice=PieScore->slices().indexOf(slice);
    //QList<QLegendMarker*>Markers=ScoreChart->legend()->markers(PieScore);
    for(QPieSlice* tmp:PieScore->slices())
    {
        if(tmp->label()==sBestSub)
        {
            //QMessageBox::information(0,0,sBestSub);
            tmp->setColor(Qt::green);
            tmp->setLabel("得分最高的科目是："+sBestSub);
            QFont font("宋体",9,QFont::Bold);
            tmp->setLabelFont(font);
            tmp->setExploded(true);
            tmp->setExplodeDistanceFactor(.1);
        }
    }
    for(QPieSlice* tmp:PieScore->slices())
    {
        if(tmp->label()==sLowSub)
        {
            //QMessageBox::information(0,0,sLowSub);
            tmp->setColor(Qt::red);
            tmp->setLabel("得分最低的科目是："+sLowSub);
            QFont font("宋体",9,QFont::Bold);
            tmp->setLabelFont(font);
            tmp->setExploded(true);
            tmp->setExplodeDistanceFactor(.1);
        }
    }
    /*sLowSub="";sBestSub="";
    sLow="";sBest="";
    sLowSubject="";sBestSubject="";
*/
//ScoreView->show();
}
void MainWindow::CLickClassSlice()
{
    //QString Level720_900="",level540_719="",level360_539="",level180_359="",level179_Low="";
    QPieSlice* slice=qobject_cast<QPieSlice*>(sender());
    int SumScore=(slice->label().mid(0,3)).toInt();
    slice->setExplodeDistanceFactor(.1);
    for(int i=0;i<tabmodel->rowCount();i++)
    {
        QModelIndex idx=tabmodel->index(i,11);
        QVariant coldata=tabmodel->data(idx);
        table->setRowHidden(i,true);
        if(coldata.toInt()>=720&&coldata.toInt()<=900&&SumScore==720)
            table->setRowHidden(i,false);
        else if(coldata.toInt()>=540&&coldata.toInt()<=719&&SumScore==540)
            table->setRowHidden(i,false);
        else if(coldata.toInt()>=360&&coldata.toInt()<=539&&SumScore==360)
            table->setRowHidden(i,false);
        else if(coldata.toInt()>=180&&coldata.toInt()<=359&&SumScore==180)
            table->setRowHidden(i,false);
        else if(coldata.toInt()<=179&&SumScore==179)
            table->setRowHidden(i,false);
    }
    slice->setExploded(true);
}
void MainWindow::do_Importbat()
{
    QFile file;
    QString str1="",sClass="",stmp="",str2="",sSchool="",SchoolName="";
    QStringList strList1,strreadList,strLista,SchoolNameList;
    QString sSchoolandGrade="";
    int Index=0,Idx=0,IdxSchool=0,IdxGrade=0;
    bool bSchool=false;
    bool bGrade=false;
    int32_t iLine=0,iCountSchoolSame=0;
    bool bFind=false;

    QString strfile1=QFileDialog::getOpenFileName(nullptr,"选择TXT文件，批量导入学生名单","批量导入学生名单","txt 文件 (*.txt)");
    if(strfile1.isEmpty())
        return;
    file.setFileName(strfile1);
    file.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream in1(&file);
    str1=in1.readLine();
    strreadList=str1.split("\n");
    SchoolNameList=str1.split(" ");
    SchoolName=SchoolNameList[0];
    //导入文件的来源
    Index=strreadList.at(iLine).indexOf("School ");
    if(Index==-1)
    {
        Index=strreadList.at(iLine).indexOf("Grade ");
        if(Index==-1)
            bFind=true;
    }
    else
    {
        Index=strreadList.at(iLine).indexOf("Grade ");//School和Grade都有
        if(Index!=-1)
        {
            //str1=in1.readLine();
            strreadList=str1.split(" ");
            sSchool=strreadList.at(0);
        }
        else if(Index==-1)
            bFind=true;
    }
    if(bFind==true)
    {
        QMessageBox::information(0,"导入数据","文件格式不正确。");
        bFind=false;
        return;
    }
    file.seek(0);
    in1.seek(0);
    str1="";
    str1=in1.readAll();
    strList1=str1.split("\n");
    strList1[0]=strList1[0].mid(strList1[0].indexOf(" ")+1);//************************************************
    strList1[0]=strList1[0].mid(strList1[0].indexOf(" ")+1);
    //QMessageBox::information(0,0,strList1[0]);
    str1=strList1.join("\n");
    file.seek(0);
    in1.seek(0);
    file.setFileName(QCoreApplication::applicationDirPath()+"/1.txt");
    file.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream inold1(&file);
    QString tmp1="";
    //10
    while(!inold1.atEnd())
    {
        tmp1=inold1.readLine();
        QStringList stmpList;
        stmpList=tmp1.split(" ");
        if(tmp1.indexOf("School")!=-1&&tmp1.indexOf("Grade ")!=-1)
            iCountSchoolSame+=strreadList.count()-3;
        else if(tmp1.indexOf("School")==-1&&tmp1.indexOf("Grade ")!=-1)
            iCountSchoolSame+=strreadList.count()-2;
        else if(tmp1.indexOf("School")==-1&&tmp1.indexOf("Grade ")==-1)
            iCountSchoolSame+=strreadList.count()-1;
        tmp1=inold1.readLine();
        if(stmpList[0]==SchoolName)
        {
            iLine++;
            if(tmp1.indexOf("School ")!=-1&&tmp1.indexOf(sSchool)==-1)//关键词有School但是校名不同
            break;
        }
        iLine++;
    }
    file.close();
    file.setFileName(QCoreApplication::applicationDirPath()+"/1.txt");
    file.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream in(&file);
    str2=in.readAll();
    strList1=str2.split("\n");
    str1=str1.trimmed();
    strList1.insert(iLine,str1);
    str1=strList1.join("\n");
    file.close();

    file.setFileName(QCoreApplication::applicationDirPath()+"/1.txt");
    file.open(QIODevice::Text|QIODevice::WriteOnly);//*****************************************改回WriteOnly
    QTextStream out(&file);
    out<<str1.trimmed();
    file.close();

    file.setFileName(QCoreApplication::applicationDirPath()+"/1.txt");
    file.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream inDoCount(&file);
    str1="";
    strreadList.clear();
    int32_t iCount=0;
    while(!inDoCount.atEnd())
    {
        str1=inDoCount.readLine();
        strreadList=str1.split(" ");
        if(str1.indexOf("School")!=-1&&str1.indexOf("Grade ")!=-1)
            iCount+=strreadList.count()-3;
        if(str1.indexOf("School")==-1&&str1.indexOf("Grade ")!=-1)
            iCount+=strreadList.count()-2;
        if(str1.indexOf("School")==-1&&str1.indexOf("Grade ")==-1)
            iCount+=strreadList.count()-1;
    }
    file.close();
    //QMessageBox::information(0,0,QString::number(iCount));//           20行
    int32_t iNewCount=0,iOldCounta=0;iLine=0;
    QString strfilea=QFileDialog::getOpenFileName(nullptr,"选择TXT文件，批量导入学生成绩名单","批量导入学生成绩名单","txt 文件 (*.txt)");
    if(strfilea.isEmpty())
        return;
    file.setFileName(strfilea);
    file.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream inExport(&file);
    str1=inExport.readAll();
    str2=str1;
    strreadList=str1.split("\n");
    iNewCount=strreadList.count();//INEWCOUNT要添加数据的行数                  20
    //QMessageBox::information(0,0,QString::number(iNewCount)); //          10行
    file.seek(0);
    inExport.seek(0);//*********************************************************************？？
    while(!inExport.atEnd())
    {
        stmp=inExport.readLine();
        Index=stmp.indexOf("School ");
        if(Index==-1)
        {
            Index=stmp.indexOf("Grade ");
            if(Index==-1)
                bFind=true;
        }
    }
    if(bFind==true)
    {
        QMessageBox::information(0,"导入数据","文件格式不正确。");
        bFind=false;
        return;
    }
    //QMessageBox::information(0,0,0);
    iLine=0;
    file.seek(0);
    inExport.seek(0);
    file.close();
    file.setFileName(QCoreApplication::applicationDirPath()+"/a.txt");
    file.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream ina(&file);
    str1=ina.readAll();
    strreadList=str1.split("\n");
    iOldCounta=strreadList.count();// a文件的行数
    //QMessageBox::information(0,0,QString::number(iOldCounta)); //      10
    if(iOldCounta+iNewCount!=iCount)
    {
        QMessageBox::information(0,"导入数据","文件格式不正确。");
        bFind=false;
        return;
    }
    str2=str2.trimmed();
    strreadList.insert(iCountSchoolSame,str2); //icount=31  new=20  iCountSchoolSame=10
    str2="";
    str2=strreadList.join("\n");
    file.close();
    file.setFileName(QCoreApplication::applicationDirPath()+"/a.txt");
    file.open(QIODevice::Text|QIODevice::WriteOnly);
    QTextStream outa(&file);
    outa<<str2.trimmed();//          str2 添加到a文件的内容
    file.close();
    tabmodel->clear();
    model->clear();
    showInfo(model,treeview);
    QMessageBox::information(0,"导入数据","文件已导入。");
}
void MainWindow::do_Import()
{
    QMessageBox::StandardButton reply;
    QFile file;
    QString str1="",sClass="",stmp="",str2="";
    QStringList strList1,strreadList,strLista;
    QString sSchoolandGrade="";
    int Index=0,Idx=0,IdxSchool=0,IdxGrade=0;
    bool bSchool=false;
    bool bGrade=false;
    int32_t iLine=0;
    bool bFind=false;
    QString strfile1=QFileDialog::getOpenFileName(nullptr,"选择TXT文件，导入学生名单","单行导入学生名单","txt 文件 (*.txt)");
    if(strfile1.isEmpty())
        return;
    file.setFileName(strfile1);
    file.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream in1(&file);
    str1=in1.readLine();
    strreadList=str1.split("\n");//添加数据只能一行一行添加
    //while(!in1.atEnd())//导入文件的来源
    //{
    Index=strreadList.at(iLine).indexOf("School ");
    if(Index!=-1)
    {
        Index=strreadList.at(iLine).indexOf(str1.left(str1.indexOf("Grade ")));
        if(Index!=-1)
        {
            stmp=strreadList.at(iLine);
            str1=stmp;
            str2=stmp;
            Index=stmp.indexOf(" ",Index+1);
            IdxSchool=Index;
            Index=stmp.indexOf(" ",Index+1);
            IdxGrade=Index;
            Idx=Index;
            Index=stmp.indexOf(" ",Index+1);
            sClass=stmp.mid(Idx,Index-Idx+1);
            stmp=stmp.mid(Index+1);
            //成都市第十五中学School 2007届Grade 高一四班
            sSchoolandGrade=str1.mid(0,IdxSchool+1).trimmed()+str2.mid(IdxSchool,IdxGrade-IdxSchool+1)+" ";
            bSchool=true;
            bFind=true;
        }

    }
    else if(Index==-1)
    {
        Index=strreadList.at(iLine).indexOf(str1.left(str1.indexOf("Grade ")));
        if(Index!=-1)
        {
            stmp=strreadList.at(iLine);
            str1=stmp;
            str2=stmp;
            Index=stmp.indexOf(" ",Index+1);
            IdxGrade=Index;
            Idx=Index;
            Index=stmp.indexOf(" ",Index+1);
            sClass=stmp.mid(Idx,Index-Idx+1).trimmed();
            stmp=stmp.mid(Index+1);
            //成都市第十五中学School 2007届Grade 高一四班
            sSchoolandGrade=str2.mid(0,Index-IdxGrade)+"Grade "+sClass;
            //QMessageBox::information(0,0,sSchoolandGrade);//+"\n"+"2007届Grade 高一四班");
            bFind=true;
            bGrade=true;
        }
    }
    //iLine++;
    //}
    iLine=0;
    file.close();
    file.setFileName(QCoreApplication::applicationDirPath()+"/1.txt");
    file.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream in(&file);
    str1=in.readAll();
    //strList1=str1.split("\n");
    strreadList=str1.split("\n");
    file.seek(0);
    while(!in.atEnd())
    {
        str1=in.readLine();
        strList1=str1.split("\n");
        sSchoolandGrade=sSchoolandGrade.trimmed();
        //QMessageBox::information(0,0,str1);
        if(str1.indexOf(sSchoolandGrade)!=-1&&bSchool==true)
        {
            str1+=" "+stmp;
            str1=str1.trimmed();
            strreadList[iLine]=str1;
            break;
        }
        else if(str1.indexOf("School ")==-1&&str1.indexOf(sSchoolandGrade)!=-1)
        {
            str1+=" "+stmp;
            str1=str1.trimmed();
            strreadList[iLine]=str1;
            break;
        }
        iLine++;

    }
    file.close();
    if(bFind==false)
    {
        QMessageBox::information(0,"导入数据","文件格式不正确。");
        return;
    }
    bFind=false;
    file.setFileName(QCoreApplication::applicationDirPath()+"/1.txt");
    file.open(QIODevice::Text|QIODevice::WriteOnly);//***************************WriteOnly
    QTextStream out(&file);
    str1=strreadList.join("\n");
    out<<str1;
    //QMessageBox::information(0,0,str1);
    file.close();

    iLine=0;
    QString strfilea=QFileDialog::getOpenFileName(nullptr,"选择TXT文件，导入学生成绩名单","单行导入学生成绩名单","txt 文件 (*.txt)");
    if(strfilea.isEmpty())
        return;
    file.setFileName(strfilea);
    file.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream inExport(&file);
    str1=inExport.readAll();
    strreadList=str1.split("\n");
    file.seek(0);
    while(!inExport.atEnd())
    {
        str1=inExport.readLine();
        Index=strreadList.at(iLine).indexOf("School ");
        if(Index!=-1)
        {
            Index=strreadList.at(iLine).indexOf("Grade ");
            if(Index!=-1)
            {
                stmp=strreadList.at(iLine);
                Index=stmp.indexOf(" ",Index+1);
                Index=stmp.indexOf(" ",Index+1);
                Idx=stmp.indexOf(" ",Index+1);
                sSchoolandGrade=strreadList.at(iLine).mid(0,Index+1);
                stmp.mid(Idx,stmp.length()-Idx+1);
                strLista.insert(iLine+1,stmp);
                //QMessageBox::information(0,0,stmp);
            }
            if(Index==-1)
               bFind=true;
        }
        iLine++;
    }
    file.close();
    if(bFind==true)
    {
        QMessageBox::information(0,"导入数据","文件格式不正确。");
        return;
    }
    file.setFileName(QCoreApplication::applicationDirPath()+"/a.txt");
    file.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream ina(&file);
    str1=ina.readAll();
    strreadList=str1.split("\n");
    file.seek(0);
    ina.seek(0);
    QStringList stmplist;
    while(!ina.atEnd())
    {
        str1=ina.readLine();
        stmplist=str1.split(" ");
        if(stmplist.size()!=15)
        {
            QMessageBox::information(0,"成绩单格式不正确","成绩单格式不正确，检查成绩单是否格式排列不符合格式    "+str1);
            return;
        }
        Index=str1.indexOf(sSchoolandGrade);
        if(Index==-1)
             break;//********************
        iLine++;
    }

    for(int i=0;i<strLista.count();i++)
         strreadList.insert(iLine+1+i,strLista[i]);
    file.setFileName(QCoreApplication::applicationDirPath()+"/a.txt");
    file.open(QIODevice::Text|QIODevice::WriteOnly);//********************************Writeon
    QTextStream outa(&file);
    str1=strreadList.join("\n");
    //QMessageBox::information(0,0,str1);
    outa<<str1;
    file.close();
    model->clear();
    showInfo(model,treeview);
    QMessageBox::information(0,"导入数据","文件已导入。");

}
QMap<QString,int> MainWindow::Champoin(QString filename,QString SchoolandGradeandClass)
{
    QString tmp1="",tmp2="",str="";
    QMap<QString,int> Arrange1;
    QMap<QString,int> Arrange2;
    QList<QString> keys1;
    QList<QString> keys2;
    QList<int> value1;
    QList<int> value2;
    QList<QString> sSameScore;
    QList<int> iSameScore;
    QStringList strtmpList;
    int32_t icount1=0,icount2=0,iValue=0,ivaltmp=0;
    int iLoop=0;
    ScoreChampion->clear();
    ScoreChampion->setFixedHeight(280);
    QFile file;
    file.setFileName(filename);
    file.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream in(&file);
    Arrange1.clear();
    while(!in.atEnd())
    {
        str=in.readLine();
        if(str.indexOf(SchoolandGradeandClass)!=-1)//School 或 Grade
        {
            strtmpList=str.split(" ");
            //QMessageBox::information(0,0,strtmpList[3]+"   "+strtmpList[13]);
            Arrange1.insertMulti(strtmpList[3],strtmpList[13].toInt());//Insert因为有相同的键值所以覆盖了同样键值，所有用insertMulti
        }
    }
    file.close();
    Arrange2=Arrange1;
    keys1=Arrange1.keys();
    value1=Arrange1.values();
    keys2=keys1;
    value2=value1;
    icount1=Arrange1.count();
    icount2=Arrange1.count();
    int itmpcomp=0;
    int32_t j=0;
    int32_t i=0;
    int32_t iArr=0;
    int32_t ikey=0;
    for(i=0;i<icount1;i++)
    {
        itmpcomp=value1[i];
        for(j=0;j<icount2;j++)
        {
            if(value2[j]>=itmpcomp)
            {
                itmpcomp=value2[j];
                ivaltmp=value2[j];
                tmp1=keys2[j];
                iLoop=j;
            }
        }
        tmp2=tmp1;
        iValue=ivaltmp;
        Arrange2.insertMulti(tmp2,iValue);
        iArr++;
        ScoreChampion->addItem("班级第"+QString::number(iArr)+"名："+tmp2+"总分："+QString::number(ivaltmp));
        value1.removeOne(itmpcomp);
        icount1-=1;
        icount2-=1;
        value2.removeAt(iLoop);
        keys2.removeAt(iLoop);

        i=0;j=0;
    }
    keys1=Arrange1.keys();
    value1=Arrange1.values();
    keys2=keys1;
    value2=value1;
    icount1=Arrange1.count();
    icount2=Arrange1.count();
    for(i=0;i<icount1;i++)
    {
        itmpcomp=value1[i];
        for(j=0;j<icount2;j++)
        {
            if(value2[j]<=itmpcomp)
            {
                itmpcomp=value2[j];
                ivaltmp=value2[j];
                tmp1=keys2[j];
                iLoop=j;
            }
        }
        iArr++;
        ScoreChampion->addItem("班级第"+QString::number(iArr)+"名："+tmp1+"总分："+QString::number(ivaltmp));
        Arrange2.insertMulti(tmp1,ivaltmp);
        break;
    }
    //ScoreChampion->addItem("班级第"+QString::number(iArr)+"名："+keys1[icount2]+"总分："+QString::number(value1[icount2]));
    /*QMapIterator<QString,int> it(Arrange2);
    while(it.hasNext())
    {
        it.next();
        QMessageBox::information(0,0,QString::number(it.value()));

    }
    */
    keys1.clear();
    value1.clear();
    keys1=Arrange2.keys();
    value1=Arrange2.values();
    /*
    for(int32_t i=0;i<Arrange2.size();i++)
    {
        for(int32_t j=0;j<Arrange1.size();j++)
        {
            if(value1[i]==value2[j])
            {
                auto it=Arrange2.find(keys1[i]);
                Arrange2.insert(it,keys1[j],value1[j]);
            }
        }
    }
    */
    return Arrange2;
}
void MainWindow::do_FindChampionClass()
{
    if(ChooseClassOrGrade->count()<=1)
        return;
    if(bSearchClass==true)
    Champoin(QCoreApplication::applicationDirPath()+"/a.txt",sSearchClass);
    bSearchClass=false;
}
void MainWindow::do_FindChampionGrade()
{
    if(ChooseClassOrGrade->count()<=1)
        return;
    if(bSearchGrade==true)
        Champoin(QCoreApplication::applicationDirPath()+"/a.txt",sSearchGrade);
        //QMessageBox::information(0,0, sSearchGrade);
        bSearchGrade=false;
}
void MainWindow::SendMsg()
{
    QString appid="",appsecret="";
    QFile file;
    file.setFileName(QCoreApplication::applicationDirPath()+"/secret-guid.xml");
    file.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream in(&file);
    QString str="";QStringList strList;
    in.readLine();
    in.readLine();
    str=in.readLine();
    int ii=str.indexOf("<AppID>");
    ii=ii+7;
    appid=str.mid(ii,str.indexOf("</AppID>")-ii);
    str="";
    str=in.readLine();
    ii=str.indexOf("<AppSecret>");
    ii=ii+11;
    appsecret=str.mid(ii,str.indexOf("</AppSecret>")-ii);
    QMessageBox::information(0,"微信密钥",appsecret);
    QMessageBox::information(0,"微信唯一标识符",appid);
    if(SendSigle==true)
        getFollowersListANDSendSingleMsg(appid,appsecret);
      getFollowersListANDSendMsg(appid,appsecret);
      SendSigle=false;
}
QJsonObject MainWindow::getFollowersListANDSendMsg(QString appid,QString appsecret)
{
    QUrl url1(QString("https://api.weixin.qq.com/cgi-bin/token?grant_type=client_credential&appid=%1&secret=%2").arg(appid).arg(appsecret));

    QNetworkAccessManager manager;
    QNetworkReply* Reply=manager.get(QNetworkRequest(url1));
    QEventLoop Loop;
    connect(Reply,&QNetworkReply::finished,&Loop,&QEventLoop::quit);
    Loop.exec();
    if(Reply->error())
    {
        QMessageBox::information(0,"微信发短信","似乎出了些问题:"+Reply->errorString());
    }
    QJsonDocument resepose1=QJsonDocument::fromJson(Reply->readAll());

    QString m_accessToken=resepose1.object()["access_token"].toString();
    QVector<QString> sparent;
    QJsonObject result;
    QVector<QString> openid;
    QUrl url(QString("https://api.weixin.qq.com/cgi-bin/user/get?access_token=%1").arg(m_accessToken));
    Reply=manager.get(QNetworkRequest(url));
    QEventLoop Loop1;
    connect(Reply,&QNetworkReply::finished,&Loop1,&QEventLoop::quit);
    Loop1.exec();
    QJsonObject response=QJsonDocument::fromJson(Reply->readAll()).object();
    QJsonArray openids=response["data"].toObject()["openid"].toArray();
    
    QUrl urlnickname(QString("https://api.weixin.qq.com/cgi-bin/user/info?access_token=%1&openid=%2&lang=zh_CN").arg(m_accessToken, openid));
    QNetworkRequest requestNickname(urlnickname);
    QNetworkReply *replyNickname= manager.get(requestNicknamee);
    connect(Reply,&QNetworkReply::finished,&Loop1,&QEventLoop::quit);
    Loop1.exec();
    if(replyNickname->error() == QNetworkReply::NoError)
    {
          QByteArray datanick=replyNickname->readAll();
          QJasonDocument docnick =QJasonDocument ::fromJason(datanick);
          QJasonObject objNick = docnick.object(); 
          if(objNick.contains("errcode"))
               if(objNick["errcode"].toInt()==0)
               QJsonArray nicknames=response["objNickname"].toObject()["nickname"].toArray();
   }
   replyNickname->deleteLater(); 
   for(QJsonValue id : openids)
          openid.push_back(id.toString());
   for(QJsonValue nickname : nicknames)
          sparent.push_back(nickname.toString());
    for(int32_t i=0;i<tabmodel->rowCount();i++)
    {
        int32_t k=0;
        QString sName= tabmodel->item(i,0)->text();
        QStringList rowData;
        rowData<<sName;
        for(k=0;tabmodel->columnCount();k++)
        {
            QModelIndex Index=tabmodel->index(i,k);
            rowData<<tabmodel->data(Index).toString();
        }
        for(int32_t j=0;j<response["total"].toInt();j++)
        {
            sparent[i]=sparent[i].mid(0,sparent[i].indexOf("的")+1);
            if(sName==sparent[i])
            {
                 QString str="考试成绩";
                 str=rowData.join("\n");
                 QJsonObject msgJson;
                 //msgJson["filter"]=QJsonObject{{"is_to_all",true}};
                 msgJson["touser"]=openid[j];
                 msgJson["msgtype"]="text";
                 msgJson["text"]=QJsonObject{{"content",str}};
                 QUrl url(QString("https://api.weixin.qq.com/cgi-bin/message/mass/sendall?access_token="+m_accessToken));
                 QNetworkRequest request(url);
                 request.setHeader(QNetworkRequest::ContentTypeHeader,"application/json");
                 manager.post(request,QJsonDocument(msgJson).toJson());

            }
        }
    }
Reply->deleteLater();
}

//wei2
void MainWindow::sendHeartbeat()
 { 
    QJsonObject obj; obj.insert("op", 1); 
if (iLastseq > 0) 
    obj.insert("d", iLastseq);
else       obj.insert("d",QJsonValue::Null); QByteArray data = QJsonDocument(obj).toJson(QJsonDocument::Compact); m_webSocket.sendTextMessage(QString::fromUtf8(data)); 
}

//wei
void MainWindow::onTextMessageReceived(const QString &message)
 {
 QStringList sz; 
 QJsonObject root = QJsonDocument::fromJson(message.toUtf8()).object(); QJsonObject d = root.value("d").toObject(); QJsonObject author = d.value("author").toObject(); sz.append(author.value("member_openid").toString());
sz.append(d.value("content").toString()); sz.append(QString::number(root.value("s").toInt())); 
szSessionId=d.value("session_id").toString());
if(root.value("op").toInt==11)
    szop= QString::number(root.value("op").toInt()); 
firstconnection=true;

iLastseq=root.value("s").toInt();
    int32_t i=0;
    
    QStringList rowData;
    int pos = sz[1].indexOf(' '); 
QString szClass=sz[1].mid(0, pos-1);
QString result = (pos >= 0) ? sz[1].mid(pos + 1).trimmed() : QString();
treeview->expandAll();
QTreeWidgetItemIterator it(treeview);
while (*it) 
{
    QTreeWidgetItem* item = *it;
    if(item->text(0).toString()==szClass.toString())
    {
        treeview->setCurrentItem(item);
        break;
    }
    ++it;
}

sz.append(result);
QString sName=sz[1];
    rowData<<sName;
    for(int32_t k=0;tabmodel->rowCount();k++)
    {
        QModelIndex Index=tabmodel->index(k,0);
if(tabmodel->data(Index).toString()==sName.toString())
{
    rowData<<tabmodel->data(Index).toString();
    i=k; 
    for(int32_t j=0;j<tabmodel->columnCount();j++)
    {
     QModelIndex Indexscore=tabmodel->index(i,j);
QString szTitle = model->headerData(j, Qt::Horizontal, Qt::DisplayRole).toString();        rowData<<szTitle<<" "<<tabmodel->data(Indexscore).toString();   
    }  
rowData<<"考试成绩:"<<rowData<<"/n";
}
} 



//QString appid;
QString path = QCoreApplication::applicationDirPath() + "/TheApp/secret-guid.xml";
QFile file(path);
if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
    QDomDocument doc;
    if (doc.setContent(&file)) {
        QDomElement root = doc.documentElement();
        QDomElement e = root.firstChildElement("AppID");
        if (!e.isNull()) {
            appid = e.text().trimmed();
        }
    }
    file.close();
}
 else
 {
    qDebug() << "打开失败:" << path;
}
szappid=appid;
getFollowersListANDSendSingleMsg(appid, sz[0], rowData, sz[2], sz[3]);

 }


void MainWindow::resumeConnection() {
    if(firstconnection==false)
        return;
if (m_webSocket.state() == QWebSocket::UnconnectedState) 
    { 
        m_heartbeatTimer->stop(); m_webSocket.open(QUrl("wss://api.bot.qq.com/websocket/"));
        return;
             
    } 
    else
    {
        QJsonObject obj;
        obj.insert("op", 1);  
      

     obj.insert("d",QJsonValue::Null);
m_webSocket.sendTextMessage( QString::fromUtf8(QJsonDocument(obj).toJson(QJsonDocument::Compact)));
  m_TimeoutTimer.setSingleShot(true); m_TimeoutTimer.setInterval(20000); 
    connect(&m_TimeoutTimer, &QTimer::timeout, this, [this]() 
    {  
        m_heartbeatTimer->stop();
       
 if(m_TimeoutTimer.remainingTime<=1000&&szop!="11")
        {
            m_webSocket.close();
        QJsonObject d;  
        d.insert("token",  QString("QQBot ") + appid); d.insert("session_id", szSessionId); d.insert("seq", iLastseq); QJsonObject obj; 
obj.insert("op", 6); 
obj.insert("d", d); 
QByteArray data = QJsonDocument(obj).toJson(QJsonDocument::Compact); m_webSocket.sendTextMessage(QString::fromUtf8(data)); 
    m_TimeoutTimer.stop();
            return;
        }
    });
  
    m_heartbeatTimer-start(); 



//qqq
QJsonObject MainWindow::getFollowersListANDSendSingleMsg(QString appid, QString openid, QString context, QString s, QString sname)
{
    //QJsonObject msgJson;
  //  QVector<QString> sparent;
   // QVector<QString> openid;
    QNetworkAccessManager manager;
    QEventLoop Loop;
    QString //m_accessToken=doc.object()["access_token"].toString();
    
}
}
             QUrl url(QString("https://api.bot.qq.com/v2/users/%1/messages").arg(openid));
             qurlResume=url;
    QNetworkRequest request(url);  request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", QByteArray("QQBot ") + m_accessToken.toUtf8());
    QJsonObject bodyObj;
    bodyObj.insert("content", context);
    bodyObj.insert("msg_type", 0);
    QByteArray body = QJsonDocument(bodyObj).toJson(QJsonDocument::Compact);
    QNetworkReply *reply = manager->post(request, body);
         }
    }
    Reply->deleteLater();
    SendSigle=false;
}




void MainWindow::onApplicationStateChanged(Qt::ApplicationState state) 
{
    resumeConnection();
}

void MainWindow::WriteActive(QString sChanged,QString sActive,QString iRevokeActLine,QString RevokeFile,QString spleContent,QString aCouple)
{
    //ireVokek被插入的行，iRevokeActLine插入行的内容的行，sActive写入动作，RevokeFile撤销的文件,spleContent replace被替换了的内容，用它修改回来
    QFile file;
    QString str="",strAll="";
    int32_t iLine=0,iPostion=0;;
    sChanged=sChanged.trimmed();
    sActive=sActive.trimmed();
    RevokeFile=RevokeFile.trimmed();
    spleContent=spleContent.trimmed();
    file.setFileName(QCoreApplication::applicationDirPath()+"/revokelog.xml");
    file.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream in(&file);
    strAll=in.readAll();
    file.seek(0);
    in.seek(0);
    if(!strAll.isEmpty())
    {
        while (!in.atEnd())
        {
            iLine++;
            in.readLine();
        }
    }
    file.close();
    file.setFileName(QCoreApplication::applicationDirPath()+"/revokelog.xml");
    file.open(QIODevice::Text|QIODevice::Append);
    QTextStream out(&file);
    QDateTime dt;
    str="[*"+QString::number(iLine)+"] "+ dt.currentDateTime().toString("yyyyMMddhhmmss")+" "+sActive+" "+sChanged+" "+spleContent+" "+RevokeFile+" "+":="+iRevokeActLine+":="+" "+aCouple+"\n";
    out<<str;
    file.close();
}
int32_t MainWindow::ResultLogNumber()
{
    QFile file;
    int32_t iLine=0;
    file.setFileName(QCoreApplication::applicationDirPath()+"revokelog.xml");
    file.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream in(&file);
    while(in.atEnd())
    {
        in.readLine();
        iLine++;
    }
    file.close();
    return iLine;
}
void MainWindow::do_resave()
{
    QFile file;
    QString str="",strAll="",strRow="";
    QStringList strList;
    int32_t iLine=0,iPostion=0;
    QString sOldData="";
    QString sReplaceData="";
    QString stmpActive="";
    QString sRevokeLine=0;
    QFile saveFile;
    int itmp1=0,itmp2=0;

    file.setFileName(QCoreApplication::applicationDirPath()+"/revokelog.xml");
    file.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream in(&file);
    while (!in.atEnd())
    {
        strRow=in.readLine();
        iLine++;
    }

    file.close();
    strList=strRow.split(" ");

    sActive=strList[2];
    if(strList[strList.count()-1]=="true")
    {
        itmp1=strRow.indexOf("*");
        itmp1=strRow.indexOf("*",itmp1+1);
        itmp2=strRow.indexOf("*",itmp1+1);
        sOldData=strRow.mid(itmp1+1,itmp2-itmp1-1);
        QString stmp5="";
        itmp2=sOldData.indexOf("Grade ");
        stmp5=sOldData.mid(1,itmp2+5);
        QString str1="";
        QStringList sList;
        file.setFileName(QCoreApplication::applicationDirPath()+"/1.txt");
        file.open(QIODevice::Text|QIODevice::ReadOnly);
        QTextStream tmpin(&file);
        str1=tmpin.readAll();
        if(str1.indexOf(stmp5)==-1)
        {
            file.close();
            file.setFileName(QCoreApplication::applicationDirPath()+"/revokelog.xml");
            file.open(QIODevice::Text|QIODevice::ReadOnly);
            QTextStream NothingIn(&file);
            str1=NothingIn.readAll();
            str1=str1.trimmed();
            sList=str1.split("\n");
            sList.removeAt(sList.count()-1);
            sList.removeAt(sList.count()-1);
            str1=sList.join("\n");
            file.close();
            file.setFileName(QCoreApplication::applicationDirPath()+"/revokelog.xml");
            file.open(QIODevice::Text|QIODevice::WriteOnly);
            QTextStream NothingOut(&file);
            NothingOut<<str1;
            file.close();
            tabmodel->clear();
            model->clear();
            showInfo(model,treeview);
            return;
        }
        file.setFileName(QCoreApplication::applicationDirPath()+"/revokelog.xml");
        file.open(QIODevice::Text|QIODevice::ReadOnly);
        QTextStream inxml(&file);
        strAll=inxml.readAll();
        strAll=strAll.trimmed();
        strList.clear();
        strList=strAll.split("\n");
        file.seek(0);
        inxml.seek(0);
        //QMessageBox::information(0,0,QString::number(strList.count()));
        strList.removeAt(strList.count()-1);
        strAll=strList.join("\n");
        file.close();
        file.setFileName(QCoreApplication::applicationDirPath()+"/revokelog.xml");
        file.open(QIODevice::Text|QIODevice::WriteOnly);
        QTextStream outxml(&file);
        outxml<<strAll.trimmed();
        file.close();

        itmp1=strRow.indexOf("{");
        itmp2=strRow.indexOf("}",itmp1+1);
        str=strRow.mid(itmp1+1,itmp2-itmp1-1);//取文件名                           //Insert,aCouple

        itmp1=strRow.indexOf("*");
        itmp1=strRow.indexOf("*",itmp1+1);
        itmp2=strRow.indexOf("*",itmp1+1);
        sOldData=strRow.mid(itmp1+1,itmp2-itmp1-1);

        file.close();
        itmp1=strRow.indexOf("+");
        itmp2=strRow.indexOf("+",itmp1+1);
        sReplaceData=strRow.mid(itmp1+1,itmp2-itmp1-1);//

        itmp1=strRow.indexOf(":=");
        itmp2=strRow.indexOf(":=",itmp1+1);
        sRevokeLine=strRow.mid(itmp1+2,itmp2-itmp1-2);

        file.setFileName(str);
        file.open(QIODevice::Text|QIODevice::ReadOnly);
        QTextStream ina(&file);
        strAll=ina.readAll();
        strList=strAll.split("\n");
        strList.insert(sRevokeLine.toInt(),sOldData);
        strAll=strList.join("\n");
        file.close();

        file.setFileName(str);
        file.open(QIODevice::Text|QIODevice::WriteOnly);
        QTextStream outa(&file);
        outa<<strAll.trimmed();
        file.close();//处理日志最后的那个文件
        //QMessageBox::information(0,0,"pause");

        file.setFileName(QCoreApplication::applicationDirPath()+"/revokelog.xml");
        file.open(QIODevice::Text|QIODevice::ReadOnly);
        QTextStream inxml1(&file);
        while (!inxml1.atEnd())
        {
            strRow=inxml1.readLine();
            iLine++;
        }
        file.seek(0);
        inxml1.seek(0);
        strAll=inxml1.readAll();
        strAll=strAll.trimmed();
        strList=strAll.split("\n");
        strList.removeAt(strList.count()-1);
        strAll=strList.join("\n");
        file.close();
        file.setFileName(QCoreApplication::applicationDirPath()+"/revokelog.xml");
        file.open(QIODevice::Text|QIODevice::WriteOnly);
        QTextStream outxml1(&file);
        outxml1<<strAll;
        file.close();

        itmp1=strRow.indexOf("{");
        itmp2=strRow.indexOf("}",itmp1+1);
        str=strRow.mid(itmp1+1,itmp2-itmp1-1);//取文件名                           //Insert,aCouple


        itmp1=strRow.indexOf("*");
        itmp1=strRow.indexOf("*",itmp1+1);
        itmp2=strRow.indexOf("*",itmp1+1);
        sOldData=strRow.mid(itmp1+1,itmp2-itmp1-1);
        stmp5="";
        itmp2=sOldData.indexOf("Grade ");
        stmp5=sOldData.mid(1,itmp2+5);

        itmp1=strRow.indexOf("+");
        itmp2=strRow.indexOf("+",itmp1+1);
        sReplaceData=strRow.mid(itmp1+1,itmp2-itmp1-1);

        itmp1=strRow.indexOf(":=");
        itmp2=strRow.indexOf(":=",itmp1+1);
        sRevokeLine=strRow.mid(itmp1+1,itmp2-itmp1-2);

        file.setFileName(str);
        //QMessageBox::information(0,0,"文件名："+str);
        file.open(QIODevice::Text|QIODevice::ReadOnly);
        QTextStream in1(&file);
        strAll=in1.readAll();
        strAll.replace(sReplaceData,sOldData);
        file.close();

        file.setFileName(str);
        file.open(QIODevice::Text|QIODevice::WriteOnly);
        QTextStream out1(&file);
        out1<<strAll.trimmed();
        file.close();
        tabmodel->clear();
        model->clear();
        showInfo(model,treeview);

        return;
    }



    itmp1=strRow.indexOf("{");
    itmp2=strRow.indexOf("}",itmp1+1);
    str=strRow.mid(itmp1+1,itmp2-itmp1-1);//取文件名                           //Insert,aCouple


    itmp1=strRow.indexOf("*");
    itmp1=strRow.indexOf("*",itmp1+1);
    itmp2=strRow.indexOf("*",itmp1+1);
    sOldData=strRow.mid(itmp1+1,itmp2-itmp1-1);

    itmp1=strRow.indexOf("+");
    itmp2=strRow.indexOf("+",itmp1+1);
    sReplaceData=strRow.mid(itmp1+1,itmp2-itmp1-1);

    itmp1=strRow.indexOf(":=");
    itmp2=strRow.indexOf(":=",itmp1+1);
    sRevokeLine=strRow.mid(itmp1+1,itmp2-itmp1-2);


    file.setFileName(str);
    file.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream ina1(&file);
    strAll=ina1.readAll();
    strList=strAll.split("\n");
    if(sActive=="replace")
    {
        if(strList[iRevokeActLine.toInt()]==sReplaceData)
            strAll.replace(strAll.indexOf(sReplaceData),sOldData);
    }
    else if(sActive=="Edit成绩")
        strAll.replace(strAll.indexOf(sReplaceData),sOldData);
    else if(sActive=="Append")
        strAll.replace(strAll.indexOf(sReplaceData),"");
    else if(sActive=="Insert"||sActive=="Insert成绩")
    {
        if(strList[iRevokeActLine.toInt()]==sReplaceData)
            strAll.replace(strAll.indexOf(sReplaceData),"");
    }
    file.setFileName(str);
    file.open(QIODevice::Text|QIODevice::WriteOnly);
    QTextStream outa1(&file);
    outa1<<strAll;
    file.close();
    file.setFileName(QCoreApplication::applicationDirPath()+"/revokelog.xml");
    file.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream delin(&file);
    /*while (!del.atEnd())
        strRow=in.readLine();
    strAll=del.readAll();
    strAll.replace(strRow,"");
    del<<strAll;
    */
    strAll=delin.readAll();
    strList=strAll.split("\n");
    strList.removeAt(strList.count()-1);
    strAll=strList.join("\n");
    file.close();
    file.setFileName(QCoreApplication::applicationDirPath()+"/revokelog.xml");
    file.open(QIODevice::Text|QIODevice::WriteOnly);
    QTextStream delout(&file);
    delout<<strAll.trimmed();
    file.close();
    model->clear();
    tabmodel->clear();
    showInfo(model,treeview);

}
void MainWindow::addTableStu(QFile& file,QString str,QString sLineStr,QStringList strList,QString tmp,QStringList strListFinal,QString strSchool,QString strGrade,QString strClass,QString strStudent,QStandardItem* ColumnItem)
{
    QStandardItem* item;
    //QMessageBox::information(0,0,stmpdirpath);
    if(tabmodel->rowCount()<=0)
        return;
    QString stmpdirpath="";
    QStringList stmplist;
    item=model->itemFromIndex(lmIdx);
    if(item->parent()->parent()->parent()->parent()->text()=="**")//&&item->parent()->parent()->parent()!=nullptr&&item->parent()->parent()!=nullptr)
        stmpdirpath=QCoreApplication::applicationDirPath()+"/"+item->parent()->parent()->parent()->text()+item->parent()->parent()->text()+item->parent()->text();
    else
        return;
    stmpdirpath+="/"+item->text()+".txt";
    file.setFileName(stmpdirpath);
    file.open(QIODevice::Text|QIODevice::ReadOnly);
    QTextStream inStu(&file);
    while(!inStu.atEnd())
    {
        sLineStr=inStu.readLine();
        strList=sLineStr.split(" ");
        if(strList.size()!=16)
        {
            QMessageBox::information(0,"成绩单格式不正确","成绩单格式不正确，检查成绩单是否格式排列不符合格式 !!!!!!!!!!!!!!   "+sLineStr);
            return;
        }
        tmp=sLineStr;
        strListFinal=sLineStr.split(" ");
        sLineStr="";
        for(int i=0;i<4;i++)
        sLineStr+=strList[i]+" ";

        if(sLineStr==strSchool+"School "+strGrade+"Grade "+strClass+" "+strStudent+" ")
        {
            str=tmp;
            int nn=0;
            QList<QStandardItem*> rowItem;
            for(int j=0;j<14;j++)//14
            {
                        //QMessageBox::information(0,0,QString::number(j)+strListFinal.at(15));
                if(j==0)
                {
                    tmp=strListFinal.at(nn+3);
                    if(tmp.lastIndexOf("School")!=-1)
                    tmp=tmp.mid(0,tmp.lastIndexOf("School"));
                    if(tmp.lastIndexOf("Grade")!=-1)
                    tmp=tmp.mid(0,tmp.lastIndexOf("Grade"));
                    ColumnItem=new QStandardItem(tmp);
                    ColumnItem->setTextAlignment(Qt::AlignCenter);
                    rowItem<<ColumnItem;
                }
                else if(j>1)
                {
                    if(nn<=12)
                    {
                        tmp=strListFinal.at(2+nn);
                        if(tmp.lastIndexOf("School")!=-1)
                        tmp=tmp.mid(0,tmp.lastIndexOf("School"));
                        if(tmp.lastIndexOf("Grade")!=-1)
                        tmp=tmp.mid(0,tmp.lastIndexOf("Grade"));
                        ColumnItem=new QStandardItem(tmp);
                        ColumnItem->setTextAlignment(Qt::AlignCenter);
                        rowItem<<ColumnItem;
                        //tabmodel->setItem(0,j,ColumnItem);
                    }
                    else if(nn==12)
                    {
                        tmp=strListFinal.at(n+1);
                        if(tmp.lastIndexOf("School")!=-1)
                        tmp=tmp.mid(0,tmp.lastIndexOf("School"));
                        if(tmp.lastIndexOf("Grade")!=-1)
                        tmp=tmp.mid(0,tmp.lastIndexOf("Grade"));
                        ColumnItem=new QStandardItem(tmp);
                        ColumnItem->setTextAlignment(Qt::AlignCenter);
                        //tabmodel->setItem(0,j,ColumnItem);
                        rowItem<<ColumnItem;
                    }
                    else if(j==13)
                    {

                         tmp=strListFinal.at(strListFinal.count()-1);
                         ColumnItem=new QStandardItem(tmp);
                         ColumnItem->setTextAlignment(Qt::AlignCenter);
                         //tabmodel->setItem(0,j,ColumnItem);
                         rowItem<<ColumnItem;
                    }

               }
               else if(j==1)
               {
                    tmp=strListFinal.at(1+nn);
                    if(tmp.lastIndexOf("School")!=-1)
                    tmp=tmp.mid(0,tmp.lastIndexOf("School"));
                    if(tmp.lastIndexOf("Grade")!=-1)
                    tmp=tmp.mid(0,tmp.lastIndexOf("Grade"));
                    ColumnItem=new QStandardItem(tmp);
                    ColumnItem->setTextAlignment(Qt::AlignCenter);
                    //tabmodel->setItem(0,j,ColumnItem);
                    rowItem<<ColumnItem;\
               }
               nn++;
            }

            tabmodel->appendRow(rowItem);
        }
    }
    file.close();
}
 void MainWindow::TrendPhoto(QString str,QChart* ScoreChart,QList<QStringList>AvgSubject,QList<QString> StudentSubjectScore,QString strStudentName,QString sSubject)
 {
     //注意如果趋势图中的坐标点都一样，视图不现实趋势图线***********************************************
     //***************************************************************************************
     QStringList strlisttmp;
     strlisttmp.clear();
     strlisttmp=str.split(" ");
     str="";
     //ScoreChart->setMargins(QMargins(20,20,20,20));
     //ScoreChart->setContentsMargins(10,10,10,10);
     ScoreView->setTransform(QTransform().scale(1,1));
     QList<QAbstractSeries*>oldseries=ScoreChart->series();
     for(QAbstractSeries* tmp:oldseries)
     {
         ScoreChart->removeSeries(tmp);//*****要删除旧图序列
         delete tmp;
     }
     QList<QAbstractAxis*>oldAxis=ScoreChart->axes();
     for(QAbstractAxis* tmp:oldAxis)
     {
         ScoreChart->removeAxis(tmp);//*****要删除旧坐标系
         delete tmp;
     }

     //
     //ScoreChart->setAnimationOptions(QChart::NoAnimation);

     QLineSeries* LineSeries2=new QLineSeries();
     QLineSeries* LineSeries=new QLineSeries();
     QValueAxis* valueAxisX=new QValueAxis();
     QValueAxis* valueAxisY=new QValueAxis();
     ScoreChart->addAxis(valueAxisX,Qt::AlignBottom);
     ScoreChart->addAxis(valueAxisY,Qt::AlignLeft);
     LineSeries2->attachAxis(valueAxisX);
     LineSeries2->attachAxis(valueAxisY);
     LineSeries->attachAxis(valueAxisX);
     LineSeries->attachAxis(valueAxisY);
     valueAxisX->setTitleText("成绩趋势图:月");
     valueAxisX->setRange(1,12);
     valueAxisX->setTickCount(10);
     valueAxisX->setLabelFormat("%d");
     valueAxisX->setMinorTickCount(3);
     //valueAxisX->setGridLineVisible(true);
     valueAxisY->setTitleText(strStudentName+":成绩趋势图");
     //valueAxisY->setRange(1,150);
     //valueAxisY->setTickCount(11);
     valueAxisY->setLabelFormat("%.1f");

     for(int i=0;i<StudentSubjectScore.count();i++)
         LineSeries2->append(i,StudentSubjectScore[i].toDouble());
     LineSeries2->setPen(QPen(Qt::green,2));
     LineSeries2->setPointsVisible(true);
     LineSeries2->setPointLabelsVisible(true);
     LineSeries2->setPointLabelsFormat("@yPoint分");
     LineSeries2->setPointLabelsColor(Qt::darkBlue);
     LineSeries2->setName(strStudentName);
     QFont font2("宋体",9,QFont::Bold,Qt::AlignRight);
     LineSeries2->setPointLabelsFont(font2);
     ScoreChart->addSeries(LineSeries2);


     QFont font("宋体",10,QFont::Bold,Qt::AlignRight);
     LineSeries->setPointLabelsFont(font);
     LineSeries->setName("全班"+sSubject+"平均成绩趋势图");
     for(int i=0;i<AvgSubject.count();i++)
         LineSeries->append(i,AvgSubject[i][0].toDouble());
     LineSeries->setPen(QPen(Qt::red,2));
     LineSeries->setPointsVisible(false);
     LineSeries->setPointLabelsVisible(false);
     LineSeries->setPointLabelsFormat("@yPoint分");
     LineSeries->setPointLabelsColor(Qt::black);

     ScoreChart->addSeries(LineSeries);
     //ScoreView->setChart(ScoreChart);
     ScoreChart->createDefaultAxes();
     ScoreView->setTransform(QTransform().scale(1,1.2));

 }
QList<int> MainWindow::RePreviousYear(int iYear)
{
    QList<int>tmp;
    if(topThree.count()<1)
        return tmp;
    QList<int> PreSocre;
    QList<QString> PreSchool;
    QList<QString> PreMajor;
    QList<int> PreSubjectNeed;
    QList<int> PreBatch;
    QList<QString> PreTypeName;
    QList<int> PreScore;
    QList<QString> PreType;
    QList<QString> PreRequirements;
    QNetworkAccessManager* manager=new QNetworkAccessManager();
    //https://api.eol.cn/web/api/?&uri=apidata/api/gk/score/province&year=2024&size=20&school_id=202
    QUrl urlScore("https://api.eol.cn/gkcx/api/");
    QUrlQuery queryScore;
    queryScore.addQueryItem("uri","apidata/api/gk/score/province");
    queryScore.addQueryItem("year",QString::number(iYear));
    queryScore.addQueryItem("size","20");
    for(int iSchool=1;iSchool<=2500;iSchool++)
    {
        queryScore.addQueryItem("school_id",QString::number(iSchool));
        urlScore.setQuery(queryScore);
        QNetworkRequest request(urlScore);
        request.setHeader(QNetworkRequest::ContentTypeHeader,"application/json");
        request.setRawHeader("User-Agent","Mozilla/5.0 (Windows NT 10.0; Win64; X64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/91.0.4472.124 Safari/537.36");
        request.setRawHeader("Accept","application/json");
        request.setRawHeader("Referer","https://www.eol.cn/");
        QNetworkReply* reply=manager->get(request);
        QEventLoop Loop;
        connect(reply,&QNetworkReply::finished,&Loop,&QEventLoop::quit);
        Loop.exec();
        QJsonDocument doc=QJsonDocument::fromJson(reply->readAll());
        QJsonArray list=doc.object()["data"].toObject()["item"].toArray();
        for(const QJsonValue &it : list)
        {
            QJsonObject obj=it.toObject();
            if(obj.isEmpty())
                continue;
            if(obj["local_batch_id"].toString()=="7")
            {
                PreSocre<<obj["min"].toInt();
                PreSchool<<obj["name"].toString();
                PreMajor<<obj["spname"].toString();
                PreRequirements<<obj["sg_info"].toString();
                PreTypeName<<obj["type_name"].toString();
            }
       }
    }
    for(int i=0;i<top3School.count();i++)
    {
        for(int j=0;j<PreSocre.count();i++)
        {
            if(PreSchool[j]==top3School[i]&&PreTypeName[j]==top3TypeName[i])
                tmp<<PreSocre[j];
        }
    }
    return tmp;
}

void MainWindow::pressAnlaxity()
{
     QList<int> listSocre;
     QList<int> listSubjectNeed;
     QList<int> listBatch;
     QList<QString> listType;
     QList<QString> listRequirements;
     QList<QString> listTypeName;
     QNetworkReply* reply;
     QJsonArray list;
     QJsonDocument doc;
     //if(!QSslSocket::supportsSsl())
     //    QMessageBox::information(0,0,"不支持");
     //QMessageBox::information(0,0,QSslSocket::sslLibraryVersionString());
     if(tabmodel->rowCount()<1)
         return;
     QNetworkAccessManager* manager=new QNetworkAccessManager();
     //manager->setRedirectPolicy(QNetworkRequest::NoLessSafeRedirectPolicy);
     //"local_batch_id":7,"local_province_id":"41","local_type_id":"2","page":1,"school_id":"459",
     //        "signsafe":"bbddec69cb7fe50f4d9ea21404d72fcf","size":10,"special_group":"","uri":"apidata/api/gkv3/plan/school","year":2023}
     //herders = {"Accept":"application/json, text/plain, */*",
     //           "User-Agent": UserAgent().random}
     //url = "https://api.eol.cn/web/api/?local_batch_id=7&local_province_id=51&local_type_id=1&page=1&school_id=459
     //&size=10&special_group=&uri=apidata/api/gkv3/plan/school&year=2023".format(page,id)
     /*
      https://api.eol.cn/web/api/?local_batch_id=7&local_province_id=51&page=1&size=20&min_score=1&special_group=&uri=apidata/api/gkv3/plan/school&year=2023&school_id=109
      */
     /*
       https://api.eol.cn/web/api/?&uri=apidata/api/gk/score/province&year=2024&school_id=109&size=20&
     */

     QUrl url("https://api.eol.cn/web/api/");
     QUrlQuery query;
     query.addQueryItem("local_batch_id","7");
     query.addQueryItem("local_province_id","51");
     query.addQueryItem("local_type_id","2");

     for(int iSchool=1;iSchool<=2500;iSchool++)
     {
         query.addQueryItem("page","1");
         query.addQueryItem("school_id",QString::number(iSchool));
         //query.addQueryItem("school_id",QString::number(109));
         query.addQueryItem("size","20");
        //query.addQueryItem("special_group","");
         query.addQueryItem("uri","apidata/api/gkv3/plan/school");
         query.addQueryItem("year","2025");
         url.setQuery(query);
         //QMessageBox::information(0,0,"start");
         QNetworkRequest request(url);
         //QMessageBox::information(0,0,url.toString());
         request.setHeader(QNetworkRequest::ContentTypeHeader,"application/json");
         request.setRawHeader("User-Agent","Mozilla/5.0 (Windows NT 10.0; Win64; X64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/91.0.4472.124 Safari/537.36");
         request.setRawHeader("Accept","application/json");
         request.setRawHeader("Referer","https://www.eol.cn/");
         reply=manager->get(request);
         //connect(reply,&QNetworkReply::finished,[&]()
         QEventLoop Loop;
         connect(reply,&QNetworkReply::finished,&Loop,&QEventLoop::quit);
         Loop.exec();
         //QMessageBox::information(0,0,QString::number(reply->readAll().size()));
         doc=QJsonDocument::fromJson(reply->readAll());
         list=doc.object()["data"].toObject()["item"].toArray();
         //QMessageBox::information(0,0,QString::number(reply->error()));
         for(const QJsonValue &it : list)
         {
             QJsonObject obj=it.toObject();
             if(obj.isEmpty())
                 continue;
              //QMessageBox::information(0,0,obj["name"].toString());
             //listSchool<<obj["name"].toString();
             QString tmp=obj["remark"].toString();
             int itmp1=0,itmp2=0;
             QStringList tmplist;
             if(tmp.contains("包含专业"))
             {
                itmp1=tmp.indexOf("包含专业：")+5;
                itmp2=tmp.indexOf("）",itmp1+1);
                tmp=tmp.mid(itmp1,itmp2-itmp1+1);
                tmplist=tmp.split("、");
                listMajor<<tmplist;
                listBatch<<obj["local_batch_name"].toInt();
                listType<<obj["local_type_name"].toString();
                listRequirements<<obj["spa_requirements"].toString();
            }
         }
     }
    QMap<QString,int> rowData;
    QMap<QString,int> rowDataMax;
    for(int i=2;i<tabmodel->columnCount()-1;i++)
    {
        QString header=tabmodel->headerData(i,Qt::Horizontal).toString();
        QModelIndex index=tabmodel->index(0,i);
        int value=tabmodel->data(index).toInt();
        rowData[header]=value;
    }
    QModelIndex type=tabmodel->index(0,13);
    QVariant tmp=tabmodel->data(type);
    QString stype=tmp.toString();
    QStringList strKeys=rowData.keys();
    int iMax=0;
    QString sSubjectMax="";
    int iSumScore=0;
    if(stype=="文科")
    {
        for(int i=6;i<9;i++)
        {
            if(i==6)
            {
                iMax=rowData.value(strKeys[i]);
                sSubjectMax=strKeys[i];
            }
            else
            {
                iMax=qMax(iMax,rowData.value(strKeys[i+1]));
                if(iMax==rowData.value(strKeys[i+1]))
                    sSubjectMax=strKeys[i+1];
                else
                    sSubjectMax=strKeys[i];
            }
        }
    }
    else if(stype=="理科")
    {
        for(int i=3;i<6;i++)
        {
           if(i==3)
           {
               iMax=rowData.value(strKeys[i]);
               sSubjectMax=strKeys[i];
           }
           else
           {
               iMax=qMax(iMax,rowData.value(strKeys[i+1]));
               if(iMax==rowData.value(strKeys[i+1]))
                    sSubjectMax=strKeys[i+1];
               else
                    sSubjectMax=strKeys[i];
           }
       }
    }
    rowDataMax.insert(sSubjectMax,iMax);
    QModelIndex idxtmp=tabmodel->index(0,tabmodel->columnCount()-2);
    iSumScore=tabmodel->data(idxtmp).toInt();
    QVector<QString> strMajorMax;
    QVector<int> ScoreMax;

    manager=new QNetworkAccessManager();
    //manager->setRedirectPolicy(QNetworkRequest::NoLessSafeRedirectPolicy);
    //"local_batch_id":7,"local_province_id":"41","local_type_id":"2","page":1,"school_id":"459",
    //        "signsafe":"bbddec69cb7fe50f4d9ea21404d72fcf","size":10,"special_group":"","uri":"apidata/api/gkv3/plan/school","year":2023}
    //herders = {"Accept":"application/json, text/plain, */*",
    //           "User-Agent": UserAgent().random}
    //url = "https://api.eol.cn/web/api/?local_batch_id=7&local_province_id=51&local_type_id=1&page=1&school_id=459
    //&size=10&special_group=&uri=apidata/api/gkv3/plan/school&year=2023".format(page,id)
    /*
     https://api.eol.cn/web/api/?&uri=apidata/api/gk/score/province&year=2024&school_id=201&size=20&
    */


    QUrl urlScore("https://api.eol.cn/gkcx/api/");
    QUrlQuery queryScore;
    queryScore.addQueryItem("uri","apidata/api/gk/score/province");
    queryScore.addQueryItem("year","2025");
    queryScore.addQueryItem("size","20");
    for(int iSchool=1;iSchool<=2500;iSchool++)
    {
        queryScore.addQueryItem("school_id",QString::number(iSchool));
        url.setQuery(queryScore);
        QNetworkRequest request(urlScore);
        request.setHeader(QNetworkRequest::ContentTypeHeader,"application/json");
        request.setRawHeader("User-Agent","Mozilla/5.0 (Windows NT 10.0; Win64; X64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/91.0.4472.124 Safari/537.36");
        request.setRawHeader("Accept","application/json");
        request.setRawHeader("Referer","https://www.eol.cn/");
        reply=manager->get(request);
        QEventLoop Loop;
        connect(reply,&QNetworkReply::finished,&Loop,&QEventLoop::quit);
        Loop.exec();
        doc=QJsonDocument::fromJson(reply->readAll());
        list=doc.object()["data"].toObject()["item"].toArray();
        for(const QJsonValue &it : list)
        {
            QJsonObject obj=it.toObject();
            if(obj.isEmpty())
               continue;
            if(obj["local_batch_id"].toString()=="7")
            {
                listSchool<<obj["name"].toString();
                listSocre<<obj["min"].toInt();
                listRequirements<<obj["sg_info"].toString();
                listTypeName<<obj["type_name"].toString();
            }
        }
    }
    for(int i=0;i<listSocre.count()-1;i++)
    {
        if(iSumScore>=listSocre[i]&&iSumScore-listSocre[i]>=30)
        {
            strMajorMax.push_back(listMajor[i]);
            ScoreMax.push_back(listSocre[i]);
        }
    }
    std::sort(ScoreMax.begin(),ScoreMax.end(),std::greater<int>());//*****************************排序
    if(ScoreMax.size()>=3)
         topThree=QVector<int>(ScoreMax.begin(),ScoreMax.begin()+3);
    else if(ScoreMax.size()==2)
         topThree=QVector<int>(ScoreMax.begin(),ScoreMax.begin()+2);
    else if(ScoreMax.size()==1)
         topThree=QVector<int>(ScoreMax.begin(),ScoreMax.begin()+1);
    QList<int> top3Socre;
    QList<int> top3Batch;
    QList<QString> top3Type;
    QList<QString> top3Requirements;

   /* QStringList top3Schooltmp;
    QStringList toptMajortmp;
    QStringList top3Socretmp;
    QStringList top3Batchtmp;
  */
    int Idx=0;
    for(int i=0;i<listSchool.count();i++)
    {
        for(int j=0;j<topThree.count();j++)
        {
            if(topThree[j]==listSocre[i])
            {
                top3School.push_back(listSchool[i]);
                top3Major.push_back(listMajor[i]);
                top3TypeName.push_back(listTypeName[i]);
                top3Socre.push_back(listSocre[i]);
                //top3Batch.push_back(listBatch[i]);
                if(listRequirements[i]!="")
                    top3Requirements.push_back(listRequirements[i]);
                top3Type.push_back(listType[i]);
                Idx++;
            }
        }
    }
    Idx=0;
//https://api.eol.cn/web/api/?&uri=apidata/api/gk/score/province&year=2024&school_id=201&size=20&

    for(int i=0;i<top3Major.count();i++)
    {
        //if(top3Requirements.count()==0||(iMax>=listRequirements[i].mid(2,listRequirements.length()-2+1)&&sSubjectMax==listRequirements[i].mid(0,2)))
        {
            if(listType[i]==2)
            {
                if(stype=="文科")
                {
                     strContent="可报考的大学："+listSchool[i];
                     strContent+="\n专业分类:"+top3TypeName[i]+"  专业："+top3Major[i];
                     strContent+="\n往年录取分数:"+QString::number(top3Socre[i]);
                     strContent+="\n录取批次:"+QString::number(top3Batch[i]);
                     strContent+="\n要求单科成绩:"+top3Requirements[i];
                     strContent+="\n"+stype;
                     strContent+="\n\n";
                     int iyear=RePreviousYear(QDate::currentDate().year()-1)[0];
                     strContent+="\n"+QString::number(iyear)+"年录取分数线:"+QString::number(iyear);
                     iyear=RePreviousYear(QDate::currentDate().year()-2)[1];
                     strContent+="\n"+QString::number(iyear)+"年录取分数线:"+QString::number(iyear);       
                     iyear=RePreviousYear(QDate::currentDate().year()-3)[2];
                     strContent+="\n"+QString::number(iyear)+"年录取分数线:"+QString::number(iyear);
                     QStandardItem* item;
                     QString stmpdirpath="";
                     item=model->itemFromIndex(lmIdx);
                     if(item->parent()->parent()->parent()->parent()->text()=="**")//&&item->parent()->parent()->parent()!=nullptr&&item->parent()->parent()!=nullptr)
                          stmpdirpath=QCoreApplication::applicationDirPath()+"/"+item->parent()->parent()->parent()->text()+item->parent()->parent()->text()+item->parent()->text();
                     else
                          return;
                     QFile file;
                     file.setFileName(QCoreApplication::applicationDirPath()+"/"+item->text()+"能被录取的学校.txt");
                     file.open(QIODevice::Text|QIODevice::WriteOnly);
                     QTextStream out(&file);
                     out<<strContent;
                     file.close();
                     reply->deleteLater();
                     QMessageBox::information(0,"达线的学院",strContent);
                }
            }
        }
    }
}
