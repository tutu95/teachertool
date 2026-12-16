#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <tfform.h>
#include <ttablewidget.h>
#include <ttreewidget.h>
#include <vector>
#include <qmessagebox.h>
#include <qstandarditemmodel.h>
#include <QApplication>
#include <QtCharts/QPieSeries>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLegend>
#include <QBoxLayout>
#include <QListWidget>
#include <QComboBox>
#include <QtNetwork/QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTimer>
#include <QList>
#include <QValueAxis>
#include <QLineSeries>
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE
using namespace QtCharts;
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    bool eventFilter(QObject* watched, QEvent* event) override;
    void closeEvent(QCloseEvent* event) override;
protected:
    QTimer timer;
    QString szchinese=""; 
    QString szenglish="";
    QString szbiology="";     
    QString szchamestry="";   
    QString szphysical = ""; 
    QString szmath = "";
    QVector<int> topThree;
    QVector<QStringList> PastArchive;
    QVector<int> SchoolArchive;
    QList<QString> top3TypeName;
    QList<int> top3Socre;
    QList<QString> listSchool;
    QList<QString> listMajor;
    QList<QString> top3School;
    QList<QString> top3Major;
    QString szSessionId;
    QString szappid;
    QString szop;
    QString strContent="";
    QPushButton* AnlaxityManjor;
    QList<QStringList> AvgSubject;
    QList<QString> StudentSubjectScore;
    QHeaderView* HeaderView;
    TFform* tform;
    QAction* resavedata;
    bool singleAdd = false;
    bool bhope=false;
    bool isLine = false;
    bool bUrge = false;
    bool bSend = false;
    bool firstconnection=false;
    QMenu* resave;
    TtableWidget* table;
    TtreeWidget* treeview;
    QPushButton* InsertButton;
    QPushButton* EditButton;
    QPushButton* SaveButton;
    QPushButton* GradeButton;
    QPushButton* ClassButton;
    QPushButton* SendButton;
    QListWidget* ScoreChampion;
    QComboBox* ChooseClassOrGrade;
    QStandardItemModel* model;
    QStandardItemModel* tabmodel;
    QItemSelectionModel* iSel;
    QModelIndex mIdx;
    QModelIndex lmIdx;
    QModelIndex rmIdx;
    QStandardItem* itemSchool;
    QStandardItem* itemGrade;
    QStandardItem* itemClass;
    QStandardItem* itemStudent;
    QStandardItem* NewAdditemSchool=nullptr;
    QStandardItem* NewAdditemGrade=nullptr;
    QStandardItem* NewAdditemClass=nullptr;
    QStandardItem* NewAdditemStudent=nullptr;
    QVector<QStandardItem* > StudentVector;
    QStandardItem* itemRoot;
    bool bAdditemClass=false;
    bool bAdditemGrade=false;
    bool bAdditemSchool=false;
    bool bAdditemRoot=false;
    bool bStudentGreen=false;

    bool SendSigle=false;
    QStringList szRespon;
    int iLastseq=0;
    //*
    bool AddNodes(QStandardItem* paramItem,QStandardItem* paramPreItem,QVariant paramdata,QModelIndex mIdx,TtreeWidget* tTreeview);
    void do_Del(QModelIndex lmIdx,QStandardItemModel* tabmodel);
    void do_Save();
    void do_Load();
    void do_build();
    QList<int> RePreviousYear(int iYear);
    void addTableStu(QFile& file,QString str,QString sLineStr,QStringList strList,QString tmp,QStringList strListFinal,QString strSchool,QString strGrade,QString strClass,QString strStudent,QStandardItem* ColumnItem);
    QJsonObject getFollowersListANDSendMsg(QString appid,QString appsecret);
    void TrendPhoto(QString str,QChart* ScoreChart,QList<QStringList>AvgSubject,QList<QString> StudentSubjectScore,QString strStudentName,QString sSubject);
    QJsonObject getFollowersListANDSendSingleMsg(QString appid, QString openid, QString context, QString s, QString sname);
    void WriteActive(QString sChanged,QString sActive,QString iRevokeActLine,QString RevokeFile,QString spleContent,QString aCouple);
    int32_t ResultLogNumber();
    QString pressAnlaxity();
    QLabel* labState;
    QStatusBar* stateBar;
    QString LookAtClass="";
    QString LookAtGrade="";
    QString LookAtSchool="";
    QTimer m_TimeoutTimer;    QDateTime m_lastRecvTime;
    QTimer *m_heartbeatTimer; 
    int m_lastSeq = 0;
    //*
private:
    Ui::MainWindow *ui;
    QString strFilename;
    QStringList strFList;
    QWebSocket m_webSocket;       QString m_gatewayUrl = QStringLiteral("wss://api.bot.qq.com/websocket/");
    void resumeConnection();        void doWebSocketConnect();   QTimer *m_probeTimer;
    //*
    void setColor(QString str,QStatusBar* stateBar);
    QString FindAllItem(QStandardItem* CurrentItem);
    void showInfo(QStandardItemModel* model,TtreeWidget* TreeValue);
    QUrl urlResume;
    int i=0;
    int j=0;
    int k=0;
    bool bClickStu=false;
    bool bClickClass=false;
    bool bClickGrade=false;
    bool bClickSchool=false;
    int Max_Count=0;
    int iJudgeCount=0;
    int l=0;int n=0;
    bool bAddSGCS=false;
    bool bAddStu=false;
    bool bNotSchool=false;
    bool bNotGrade=false;
    //*
    struct iTemandString
    {
        QStandardItem* item;
        QString School;
    };
    struct iTemandmIdx
    {
        QStandardItem* item;
        int iMidx;
    };
    struct sonAndparent
    {
        QStandardItem* sonItem;
        QStandardItem* parentItem ;
    };
    QVector<iTemandmIdx> Reditem;
    QVector<sonAndparent> AttachNode;
    bool bStudent=false;
    QVector<iTemandString> isOpenRow;
    bool bisInsert=false;
    bool bisEdit=false;
    QLabel* MatheLabel;
    QLabel* EnglishLabel;
    QLabel* ChineseLabel;
    QLabel* PhisyLabel;
    QLabel* ChamestryLabel;
    QLabel* HistoryLabel;
    QLabel* PoliticsLabel;
    QLabel* GObalLabel;
    QLabel* SumLabel;
    QLabel* StudentPieContainers;
    QChart* ScoreChart;
    QChartView* ScoreView;
    QPieSeries* PieScore;
    QString sBest="";
    QString sLow="";
    QString sBestSubject="";
    QString sLowSubject="";
    QString sBestSub="";
    QString sLowSub="";
    int32_t iResultLineNumber(QStandardItem* SearchItem);
    QMap<QString,int> Champoin(QString filename,QString SchoolandGradeandClass);
    QHBoxLayout* ScoreLayout;
    QHBoxLayout* ScoreGroupLayout;
    QVBoxLayout* ScoreButtonLayout;
    QString sSearchClass="";
    QString sSearchGrade="";
    bool bSearchGrade=false;
    bool bSearchClass=false;
    int32_t ireVoke=0;
    QString sActive="";
    QString iRevokeActLine=0;
    QString RevokeFile="";
    QString spleContent="";
    QString sChanged="";
    QString aCouple="";
public slots:
    void onApplicationStateChanged(Qt::ApplicationState state);
    void onProbeTimeout(); 
    void onProbeReply(); 

    void showTableInfo(QStandardItemModel* model,QStandardItemModel* tabmodel,TtableWidget* TableValue,TtreeWidget* Treeview);
    void middleFunc();
    void btnInsertData(QStandardItemModel* model,QStandardItemModel* tabmodel,TtableWidget* TableValue,TtreeWidget* Treeview,QModelIndex lmIdx);
    void InsertmiddleFunc();
    void btnEditData(QStandardItemModel* model,QStandardItemModel* tabmodel,TtableWidget* TableValue,TtreeWidget* Treeview,QModelIndex lmIdx);
    void EditmiddleFunc();
    void SaveTable(QStandardItemModel* model,QStandardItemModel* tabmodel,TtableWidget* TableValue,TtreeWidget* Treeview,QModelIndex lmIdx);
    void SavemiddleFunc();
    void DelmiddleFunc();
    void ClickSlice();
    void CLickClassSlice();
    void do_Import();
    void do_Importbat();
    void do_FindChampionClass();
    void do_FindChampionGrade();
    void SendMsg();
    void do_resave();
    void onWebSocketConnected();
    void sendHeartbeat();
    QString sendhomework();
    void onTextMessageReceived(const QString &message);
    void onWebSocketDisconnected();
    //void IrevokemiddleFunc();
signals:
    void NotUseful(QStandardItemModel* model,QStandardItemModel* tabmodel,TtableWidget* TableValue,TtreeWidget* Treeview);
    void NotUsefulInsertData(QStandardItemModel* model,QStandardItemModel* tabmodel,TtableWidget* TableValue,TtreeWidget* Treeview,QModelIndex lmIdx);
    void NotUsefulEditData(QStandardItemModel* model,QStandardItemModel* tabmodel,TtableWidget* TableValue,TtreeWidget* Treeview,QModelIndex lmIdx);
    void NotUsefulSaveData(QStandardItemModel* model,QStandardItemModel* tabmodel,TtableWidget* TableValue,TtreeWidget* Treeview,QModelIndex lmIdx);
    void NotUsefulDel(QModelIndex lmIdx,QStandardItemModel* tabmodel);
    //void NotUsefulReSave(QString sChanged,QString sActive,int32_t iRevokeActLine,QString RevokeFile,QString spleContent,bool aCouple);
};
#endif // MAINWINDOW_H
