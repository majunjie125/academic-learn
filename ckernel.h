#ifndef CKERNEL_H
#define CKERNEL_H

#include <QObject>
#include "maindialog.h"
#include "packdef.h"
#include "logindialog.h"
#include"common.h"

//核心处理类
//单例
//1.构造 拷贝构造 析构 私有化   2.提供静态的、公有的获取对象的方法

//协议映射表

//类成员函数指针
class CKernel;
typedef void (CKernel::* PFUN)(unsigned int lSendIP , char* buf , int nlen );

//#include <INetMediator.h>
class INetMediator;

//#define USE_SERVER 1

class CKernel : public QObject
{
    Q_OBJECT
private:
    explicit CKernel(QObject *parent = nullptr);
    explicit CKernel(const CKernel & kernel){ }
    ~CKernel(){ }

    void loadInitFile();
    void setNetPackMap();
    void setSystemPath();

signals:
    void SIG_updateUploadFileProgress( int timestamp, int pos );
    void SIG_updateDownloadFileProgress( int timestamp, int pos );
public:
    static CKernel * getInstance(){
        static CKernel kernel;
        return &kernel;
    }

private slots:
    /// 普通槽函数
    void slot_destory();
    void slot_registerCommit(QString tel,QString password,QString name);
    void slot_loginCommit(QString tel,QString password);
    //什么绝对路径的文件，上传到什么目录下
    void slot_uploadFile(QString path,QString dir);
    //上传什么路径的文件夹，到什么目录下
    void slot_uploadFolder(QString path,QString dir);
    void slot_getCurDirFileList();
    //下载文件信号，什么文件id，什么目录下的文件 下载
    void slot_downloadFile(int fileid,QString dir);
    //下载文件信号，什么文件id，什么目录下的文件夹 下载
    void slot_downloadFolder(int fileid,QString dir);
    //什么路径下创建什么名字的文件夹
    void slot_addFolder(QString name,QString dir);
    //改变路径
    void slot_changeDir(QString dir);
    //分享 什么目录下面的文件列表
    void slot_shareFile(QVector<int> fileArray,QString dir);
    //获取个人所有分享
    void slot_getMyShare();
    //获取什么分享码的文件 添加到什么目录
    void slot_getShareByLink(int code,QString dir);
    //删除什么目录下的一系列文件（文件id 数组）
    void slot_deleteFile(QVector<int> fileidArray, QString dir);
    //设置上传暂停 0开始 1暂停
    void slot_setUploadPause(int timestamp,int isPause);
    //设置下载暂停 0开始 1暂停
    void slot_setDownloadPause(int timestamp,int isPause);

    ///网络响应槽函数
    void slot_dealClientData(unsigned int lSendIP , char* buf , int nlen );
    void slot_dealLoginRs(unsigned int lSendIP , char* buf , int nlen);
    void slot_dealRegisterRs(unsigned int lSendIP , char* buf , int nlen);
    void slot_dealUploadFileRs(unsigned int lSendIP , char* buf , int nlen);
    void slot_dealFileContentRs(unsigned int lSendIP , char* buf , int nlen);
    void slot_dealGetFileInfotRs(unsigned int lSendIP , char* buf , int nlen);
    void slot_dealFileHeaderRq(unsigned int lSendIP , char* buf , int nlen);
    void slot_dealFileContentRq(unsigned int lSendIP , char* buf , int nlen);
    void slot_dealAddFolderRs(unsigned int lSendIP , char* buf , int nlen);
    void slot_dealQuickUploadRs(unsigned int lSendIP , char* buf , int nlen);
    void slot_dealShareFileRs(unsigned int lSendIP , char* buf , int nlen);
    void slot_dealMyShareRs(unsigned int lSendIP , char* buf , int nlen);
    void slot_dealGetShareRs(unsigned int lSendIP , char* buf , int nlen);
    void slot_dealFolderHeadRq(unsigned int lSendIP , char* buf , int nlen);
    void slot_dealDeleteFileRs(unsigned int lSendIP , char* buf , int nlen);
#ifdef USE_SERVER
    void slot_dealServerData(unsigned int lSendIP , char* buf , int nlen );
#endif

private:
    void SendData(char * buf,int len);
private:
    MainDialog * m_mainDialog;
    loginDialog * m_loginDialog;

    QString m_ip;
    QString m_port;
    QString m_name;
    int m_id;
    QString m_curDir; //网盘当前的目录
    QString m_sysPath;//默认存储的系统路径（绝对路径）,exe同级下NetDisk文件夹下

    INetMediator * m_tcpClient;
    //key 时间戳 hhmmsszzz  value文件信息
    std::map<int,FileInfo>m_mapTimestampToFileInfo;

#ifdef USE_SERVER
    INetMediator * m_tcpServer;
#endif

    PFUN m_netPackMap[_DEF_PACK_COUNT];

    //退出标志
    bool m_quit;
};

#endif // CKERNEL_H
