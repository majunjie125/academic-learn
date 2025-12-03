#include "ckernel.h"
#include <QDebug>
#include"TcpClientMediator.h"
#include"TcpServerMediator.h"
#include<QThread>

//协议映射表
#define NetMap(a)  m_netPackMap[a - _DEF_PACK_BASE]
void CKernel::setNetPackMap()
{
    memset(m_netPackMap,0,sizeof(PFUN)*_DEF_PACK_COUNT );
    //协议映射表 key 协议头偏移量  value 函数指针
    //通过协议头找到对应处理函数  类成员函数指针
    //m_netPackMap[_DEF_PACK_LOGIN_RS - _DEF_PACK_BASE] = &CKernel::slot_dealLoginRs;
    NetMap(_DEF_PACK_REGISTER_RS) =&CKernel::slot_dealRegisterRs;
    NetMap(_DEF_PACK_LOGIN_RS) =&CKernel::slot_dealLoginRs;
    NetMap(_DEF_PACK_UPLOAD_FILE_RS) =&CKernel::slot_dealUploadFileRs;
    NetMap(_DEF_PACK_FILE_CONTENT_RS) =&CKernel::slot_dealFileContentRs;
    NetMap(_DEF_PACK_GET_FILE_INFO_RS) =&CKernel::slot_dealGetFileInfotRs;
    NetMap(_DEF_PACK_FILE_HEADER_RQ) =&CKernel::slot_dealFileHeaderRq;
    NetMap(_DEF_PACK_FILE_CONTENT_RQ) =&CKernel::slot_dealFileContentRq;
    NetMap(_DEF_PACK_ADD_FOLDER_RS) =&CKernel::slot_dealAddFolderRs;
    NetMap(_DEF_PACK_QUICK_UPLOAD_RS) =&CKernel::slot_dealQuickUploadRs;
    NetMap(_DEF_PACK_SHARE_FILE_RS) =&CKernel::slot_dealShareFileRs;
    NetMap(_DEF_PACK_MY_SHARE_RS) =&CKernel::slot_dealMyShareRs;
    NetMap(_DEF_PACK_GET_SHARE_RS)   = &CKernel::slot_dealGetShareRs;
    NetMap(_DEF_PACK_FOLDER_HEADER_RQ)   = &CKernel::slot_dealFolderHeadRq;
    NetMap(_DEF_PACK_DELETE_FILE_RS)   = &CKernel::slot_dealDeleteFileRs;
}

//系统路径组成：exe 同级  ./NetDisk
#include<QDir>
#include<QCoreApplication>
void CKernel::setSystemPath()
{
    QString path = QCoreApplication::applicationDirPath() + "/NetDisk";
    QDir dir;
    //没有文件夹，创建
    if(!dir.exists(path)){
        dir.mkdir(path); //只能创建一层
    }
    //默认路径
    m_sysPath = path;
}

#include"md5.h"
#define MD5_KEY "1234"
//生成MD5函数
static std::string getMD5(QString val){ //static 当前函数可用
    QString s = QString("%1_%2").arg(val).arg(MD5_KEY); //密码，key值 密码和盐值拼接起来
    MD5 md(s.toStdString());
    qDebug()<<s<<"md5: "<<md.toString().c_str();
    return md.toString();
}

#include<QTextCodec>

// QString -> char* gb2312
void Utf8ToGB2312( char* gbbuf , int nlen ,QString& utf8)
{
    //转码的对象
    QTextCodec * gb2312code = QTextCodec::codecForName( "gb2312");
    //QByteArray char 类型数组的封装类 里面有很多关于转码 和 写IO的操作
    QByteArray ba = gb2312code->fromUnicode( utf8 );// Unicode -> 转码对象的字符集

    strcpy_s ( gbbuf , nlen , ba.data() );
}
//获取文件md5
static std::string getFileMD5(QString path){
    //打开文件，读取文件内容，读到md5类，生成md5
    FILE * pFile = nullptr;
    //fopen 如果有中文，支持ANSI编码，使用ascII码
    //path里面是utf8编码（qt默认）
    char buf[1000] = "";
    Utf8ToGB2312(buf,1000,path);
    pFile = fopen(buf,"rb");//二进制只读
    if(!pFile){
        qDebug()<<"file md5 open fail";
        return string();
    }
    int len = 0;
    MD5 md;
    do{
        //缓冲区，一次读多少，读多少次，文件指针 返回值读成功次数
        len = fread(buf,1,1000,pFile);
        md.update(buf,len);//不断拼接文本，不断更新md5

        //为了避免阻塞窗口线程，影响事件循环 ，加入下面的处理 将信号取出并执行
        QCoreApplication::processEvents( QEventLoop::AllEvents , 100 );
    }while(len >0);
    fclose(pFile);
    qDebug()<<"file md5:"<<md.toString().c_str();
    return md.toString();
}

void CKernel::SendData(char *buf, int len)
{
    //发给服务器
    m_tcpClient->SendData(0,buf,len);
}



CKernel::CKernel(QObject *parent) : QObject(parent),m_id(0),m_curDir("/"),m_quit(false)
{
    //设置协议映射
    setNetPackMap();
    //加载配置文件
    loadInitFile();

    //设置默认路径
    setSystemPath();

#ifdef USE_SERVER
    m_tcpServer = new TcpServerMediator;
    connect(m_tcpServer,SIGNAL(SIG_ReadyData(uint,char*,int)),
            this,SLOT(slot_dealServerData(uint,char*,int))  );
    m_tcpServer->OpenNet();
#endif
    m_tcpClient = new TcpClientMediator;

    connect(m_tcpClient,SIGNAL(SIG_ReadyData(uint,char*,int)),
            this,SLOT(slot_dealClientData(uint,char*,int))  );

    //客户端
    m_tcpClient->OpenNet(m_ip.toStdString().c_str(),m_port.toInt());  //连接配置文件
    m_loginDialog = new loginDialog;
    m_loginDialog->show();
    connect(m_loginDialog,SIGNAL(SIG_registerCommit(QString ,QString ,QString )), this,SLOT(slot_registerCommit(QString ,QString ,QString ))  );
    connect(m_loginDialog,SIGNAL(SIG_loginCommit(QString ,QString)), this,SLOT(slot_loginCommit(QString ,QString))  );

    m_mainDialog = new MainDialog;
    connect(m_mainDialog,SIGNAL(SIG_close()) , this, SLOT(slot_destory()) );
    connect(m_mainDialog,SIGNAL(SIG_uploadFile(QString ,QString)) ,
            this, SLOT(slot_uploadFile(QString ,QString )) );//上传文件信号发给核心类,信号在主窗口，槽函数在核心类
    connect(this,SIGNAL(SIG_updateUploadFileProgress( int,int )),
            m_mainDialog,SLOT(slot_updateUploadFileProgress(int, int)));
    connect(m_mainDialog,SIGNAL(SIG_downloadFile(int,QString)),
            this,  SLOT(slot_downloadFile(int,QString))   );
    connect(m_mainDialog,SIGNAL(SIG_downloadFolder(int,QString)),
            this,  SLOT(slot_downloadFolder(int,QString))   );
    connect(this,SIGNAL(SIG_updateDownloadFileProgress(int,int)),
            m_mainDialog,SLOT(slot_updateDownloadFileProgress(int,int)));
    connect(m_mainDialog,SIGNAL(SIG_addFolder(QString,QString)),
            this,  SLOT(slot_addFolder(QString,QString))  );
    connect(m_mainDialog,SIGNAL(SIG_changeDir(QString)),
            this,  SLOT(slot_changeDir(QString)) );
    connect(m_mainDialog,SIGNAL(SIG_uploadFolder(QString,QString)),
            this,  SLOT(slot_uploadFolder(QString,QString)) );
    connect(m_mainDialog,SIGNAL(SIG_shareFile(QVector<int>,QString)),
            this,SLOT(slot_shareFile(QVector<int>,QString)));
    connect(m_mainDialog,SIGNAL(SIG_getShareByLink(int,QString)),
            this,SLOT(slot_getShareByLink(int,QString)));
    connect(m_mainDialog,SIGNAL(SIG_deleteFile(QVector<int>,QString)),
            this,SLOT(slot_deleteFile(QVector<int>,QString)));
    connect(m_mainDialog,SIGNAL(SIG_setUploadPause(int,int)),
            this,SLOT(slot_setUploadPause(int,int)));
    connect(m_mainDialog,SIGNAL(SIG_setDownloadPause(int,int)),
            this,SLOT(slot_setDownloadPause(int,int)));


    //m_mainDialog->show();

#ifdef USE_SERVER
    //测试 对服务器发送数据
    char strBuf[100] = "hello server";
    m_tcpClient->SendData( 0 ,strBuf ,strlen("hello server") + 1 );//客户端一定是发给服务器的,套接字参数随意
#endif

//    STRU_LOGIN_RQ rq;
//    m_tcpClient->SendData(0,(char*)&rq,sizeof(rq));
}

#include <QCoreApplication>
#include<QFileInfo>
#include<QSettings>  //配置文件使用的类
void CKernel::loadInitFile()
{
    //给默认值
    m_ip = "192.168.32.1";
    m_port = "8001";
    //获取exe目录  C:/build-Debug
    QString path = QCoreApplication::applicationDirPath() + "/config.ini";
    //根据目录看文件是否存在，存在加载，不存在创建并写入默认值
    QFileInfo info(path);
    if(info.exists()){
        //存在
        QSettings setting(path,QSettings::IniFormat);
        //打开组
        setting.beginGroup("net");
        //读取
        QVariant strIP =  setting.value("ip","");
        QVariant strPort = setting.value("port","");
        if(!strIP.toString().isEmpty()) m_ip = strIP.toString();
        if(!strPort.toString().isEmpty()) m_port = strPort.toString();
        //关闭组
        setting.endGroup();
    }else{
        QSettings setting(path,QSettings::IniFormat);  //创建
        //打开组
        setting.beginGroup("net");
        //设置key value
        setting.setValue("ip",m_ip);
        setting.setValue("port",m_port);
        //关闭组
        setting.endGroup();
    }
    qDebug() << "ip:"<<m_ip<<" "<<"port:"<<m_port;
}

void CKernel::slot_destory(){
    m_quit = true;
    qDebug()<<__func__;
    m_tcpClient->CloseNet();
    delete m_tcpClient;

    delete m_mainDialog;
    delete m_loginDialog;

}

void CKernel::slot_registerCommit(QString tel, QString password, QString name)
{
    //发包
    STRU_REGISTER_RQ rq;
    strcpy(rq.tel,tel.toStdString().c_str() );
    //strcpy(rq.password,password.toStdString().c_str() );
    strcpy(rq.password,getMD5(password).c_str() );
    //兼容中文
    std::string strName = name.toStdString();
    strcpy(rq.name,strName.c_str());

    //发给服务器
    SendData((char*)&rq,sizeof(rq));
}

void CKernel::slot_loginCommit(QString tel, QString password)
{
    //发包
    STRU_LOGIN_RQ rq;
    strcpy(rq.tel,tel.toStdString().c_str() );
    //strcpy(rq.password,password.toStdString().c_str() );
    strcpy(rq.password,getMD5(password).c_str() );
    //发给服务器
    SendData((char*)&rq,sizeof(rq));
}

#include<QFileInfo>
#include<QDateTime>
//上传文件槽函数
void CKernel::slot_uploadFile(QString path, QString dir)
{
    QFileInfo qfileInfo(path);
    //文件信息存储
    FileInfo info;
    info.absolutePath = path;
    info.dir = dir;
    info.md5 = QString::fromStdString(getFileMD5(path));
    info.name = qfileInfo.fileName();
    info.size = qfileInfo.size(); //fopen fseek ftel
    info.time = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    info.type = "file";

    char buf[1000] = "";
    Utf8ToGB2312(buf,1000,path);
    info.pFile = fopen(buf,"rb");
    if(!info.pFile){
        qDebug()<<"file open fail";
    }

    int timestamp = QDateTime::currentDateTime().toString("hhmmsszzz").toInt();
    //bug修复，反复检测时间戳是否存在
    while(m_mapTimestampToFileInfo.count(timestamp) > 0){
        timestamp++;
    }
    info.timestamp = timestamp;

    qDebug()<<"timestamp:"<<timestamp;
    //存储到map里卖弄，key时间戳，value文件信息
    m_mapTimestampToFileInfo[timestamp] = info;

    //发上传文件请求
    STRU_UPLOAD_FILE_RQ rq;
    //兼容中文
    std::string stdDir = dir.toStdString();
    strcpy(rq.dir,stdDir.c_str());
    //兼容中文
    std::string strName = info.name.toStdString();
    strcpy(rq.fileName,strName.c_str());
    strcpy(rq.fileType ,"file");
    strcpy(rq.md5,info.md5.toStdString().c_str());
    rq.size = info.size;
    strcpy(rq.time,info.time.toStdString().c_str());
    rq.timestamp = timestamp;
    rq.userid = m_id;
    SendData((char*)&rq,sizeof(rq));
}

void CKernel::slot_uploadFolder(QString path, QString dir)
{
    qDebug()<<__func__;
    QFileInfo info(path);//用于获取文件名字
    QDir dr(path);
    //当前文件夹的处理 addFolder c:/项目，下面是有 /0314/  /0527/  1.txt 上传到 /05/
    //qDebug()<<"folder:"<<info.fileName()<<"dir:"<<dir;
    slot_addFolder( info.fileName() , dir );
    //获取文件夹下面一层 所有文件的路径(文件信息)
    QFileInfoList lst = dr.entryInfoList( ); //获取路径下所有文件的文件信息列表
    // 遍历所有文件
    QString newDir = dir + info.fileName() + "/";
    for( int i = 0 ; i < lst.size() ; ++i )
    {
        QFileInfo file = lst.at( i );
        //如果是 . 继续
        if(  file.fileName() == "." ) continue;
        //如果是 .. 继续
        if( file.fileName() == ".." ) continue;
        //如果是文件 uploadFile  ->  路径 文件信息的绝对路径  传到什么目录 /05/项目
        if( file.isFile() ){
            qDebug() <<"file:" << file.absoluteFilePath() <<" dir:" << newDir;
            slot_uploadFile( file.absoluteFilePath(), newDir); // 1.txt -> /05/项目
        }
        //如果是文件夹 slot_uploadFolder 递归
        if( file.isDir() ){
            slot_uploadFolder( file.absoluteFilePath() , newDir  );
        }
    }
}

void CKernel::slot_getCurDirFileList()
{
    //向服务器发送获取当前目录文件列表
    STRU_GET_FILE_INFO_RQ rq;
    rq.userid = m_id;
    //兼容中文
    std::string strDir = m_curDir.toStdString();
    strcpy( rq.dir, strDir.c_str() );
    SendData( (char*)&rq, sizeof(rq) );
}


void CKernel::slot_downloadFile(int fileid, QString dir)
{
    //写请求
    STRU_DOWNLOAD_FILE_RQ rq;
    //兼容中文
    std::string strDir = dir.toStdString();
    strcpy( rq.dir , strDir.c_str() );
    rq.fileid = fileid;
    rq.timestamp = QDateTime::currentDateTime().toString("hhmmsszzz").toInt();
    rq.userid = m_id;
    SendData( (char*)&rq , sizeof(rq) );
}

void CKernel::slot_downloadFolder(int fileid, QString dir)
{
    STRU_DOWNLOAD_FOLDER_RQ rq;
    string strDir = dir.toStdString();
    strcpy(rq.dir,strDir.c_str());
    rq.fileid = fileid;
    int timestamp = QDateTime::currentDateTime().toString("hhmmsszzz").toInt();
    while(m_mapTimestampToFileInfo.count(timestamp) > 0){
        timestamp++;
    }
    rq.timestamp = timestamp;
    rq.userid = m_id;
    SendData((char*)&rq,sizeof(rq));
}

//新建文件夹
void CKernel::slot_addFolder(QString name, QString dir)
{
    //发请求包
    STRU_ADD_FOLDER_RQ rq;

    string strDir = dir.toStdString();
    strcpy( rq.dir , strDir.c_str() );

    string strName = name.toStdString();
    strcpy(rq.fileName , strName.c_str() );

    string strTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss").toStdString();
    strcpy( rq.time , strTime.c_str() );

    rq.timestamp = QDateTime::currentDateTime().toString("hhmmsszzz").toInt();

    rq.userid = m_id;

    SendData((char*)&rq , sizeof(rq) );
}

//改变路径
void CKernel::slot_changeDir(QString dir)
{
    //更新当前目录
    m_curDir = dir;
    //刷新列表
    m_mainDialog->slot_deleteAllFileInfo();
    slot_getCurDirFileList();
}

void CKernel::slot_shareFile(QVector<int> fileArray, QString dir)
{
    //打包
    int packlen = sizeof(STRU_SHARE_FILE_RQ) + sizeof(int) * fileArray.size();
    STRU_SHARE_FILE_RQ * rq = (STRU_SHARE_FILE_RQ *)malloc(packlen);
    rq->init();
    rq->itemCount = fileArray.size();
    for(int i =0;i < fileArray.size();++i){
        rq->fileidArray[i] = fileArray[i];
    }
    rq->userid = m_id;
    std::string strDir = dir.toStdString();
    strcpy(rq->dir,strDir.c_str());
    QString time = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    strcpy(rq->shareTime,time.toStdString().c_str());
    SendData((char*)rq,packlen);
    free(rq);
}

//客户端处理数据
#include<QMessageBox>
#include<QDebug>
void CKernel::slot_dealClientData(unsigned int lSendIP, char *buf, int nlen)
{
    //服务端已经处理并发了数据，客户端的处理函数也要处理
//    QString s = QString("来自服务端:%1").arg( QString::fromStdString( buf ) );
//    QMessageBox::about( NULL , "提示" , s ); //about 阻塞的 模态窗口
      int type = *(int*)buf;
      qDebug()<<__func__;

      //通过协议头，拿到处理函数，并执行
      if(type>=_DEF_PACK_BASE && type<_DEF_PACK_BASE + _DEF_PACK_COUNT){
          PFUN pf = NetMap(type);
          if(pf){
              (this->*pf)(lSendIP,buf,nlen);
          }
      }

      delete[] buf;
}

void CKernel::slot_dealLoginRs(unsigned int lSendIP, char *buf, int nlen)
{
    qDebug()<<__func__;
    //拆包
    STRU_LOGIN_RS * rs = (STRU_LOGIN_RS*)buf;
    //不同结果，不同提示
    switch(rs->result){
        case tel_not_exist:
            QMessageBox::about(m_loginDialog,"提示","电话号码不存在，登录失败");
            break;
        case password_error:
            QMessageBox::about(m_loginDialog,"提示","密码错误，登录失败");
            break;
        case login_success:
            //前台
            m_loginDialog->hide();
            m_mainDialog->show();
            //后台
            m_name = rs->name;
            m_id = rs->userid;

            m_mainDialog->slot_setInfo(m_name);

            //获取根目录下文件列表
            m_curDir = "/";
            slot_getCurDirFileList();

            //刷新 发获取请求
            slot_getMyShare();

            break;
    }
}

void CKernel::slot_dealRegisterRs(unsigned int lSendIP, char *buf, int nlen)
{
    qDebug()<<__func__;
    //拆包
    STRU_REGISTER_RS * rs = (STRU_REGISTER_RS*)buf; //服务器发来的注册响应
    //不同结果，不同提示
    switch(rs->result){
    case tel_is_exist:
        QMessageBox::about(m_loginDialog,"提示","电话号码已存在，注册失败");
        break;
    case name_is_exist:
        QMessageBox::about(m_loginDialog,"提示","名字已存在，注册失败");
        break;
    case register_success:
        QMessageBox::about(m_loginDialog,"提示","注册成功");
        break;
    }
}

//上传文件回复的处理
void CKernel::slot_dealUploadFileRs(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_UPLOAD_FILE_RS * rs = (STRU_UPLOAD_FILE_RS *)buf;
    rs->fileid;
    rs->result;
    rs->timestamp;

    //首先看结果是否为真
    if(!rs->result){
        qDebug()<<"上传失败";
        return;
    }
    //为真
        //获取文件信息
        if(m_mapTimestampToFileInfo.count(rs->timestamp) == 0){
            qDebug()<<"not found";
            return;
        }
        FileInfo & info = m_mapTimestampToFileInfo[rs->timestamp];
        //更新fileid
        info.fileid = rs->fileid;
        //插入上传信息到"上传中"的控件里 todo
        m_mainDialog->slot_insertUploadFile(info);
        //发送文件块（内容）请求
        STRU_FILE_CONTENT_RQ rq;
        rq.fileid = rs->fileid;
        rq.timestamp = rs->timestamp;
        rq.userid = m_id;
        rq.len = fread(rq.content,1,_DEF_BUFFER,info.pFile);

        SendData((char*)&rq,sizeof(rq));
}

//上传文件块回复处理
void CKernel::slot_dealFileContentRs(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_FILE_CONTENT_RS * rs = (STRU_FILE_CONTENT_RS *)buf;

    //找文件信息结构体
    if( m_mapTimestampToFileInfo.count( rs->timestamp) == 0 ) {
        qDebug() << "file not found";
        return;
    }
    FileInfo & info = m_mapTimestampToFileInfo[ rs->timestamp ];

    //判断是否暂停
    while( info.isPause )
    {
        //sleep();
        QThread::msleep( 100 );
        //为了避免阻塞窗口线程，影响事件循环 ，加入下面的处理 将信号取出并执行
        QCoreApplication::processEvents( QEventLoop::AllEvents , 100 );
        //避免程序退出一直卡在这里
        if(m_quit) return;
    }

    //结果
    if( !rs->result ){
        //假 跳回
        fseek( info.pFile , -1*( rs->len) , SEEK_CUR );
    }else{
        //真 pos +len
        info.pos += rs->len;
        // 更新上传进度 todo
        //方案1：写信号槽 考虑多线程
        //方案2：直接调用 一定是当前函数在主线程
        Q_EMIT SIG_updateUploadFileProgress( info.timestamp, info.pos );
        // 判断是否结束
        if( info.pos >= info.size ){
            //是 关闭文件 回收 返回
            fclose( info.pFile);
            m_mapTimestampToFileInfo.erase( rs->timestamp );


            slot_getCurDirFileList();

            return;
        }
    }
    //发文件块
    STRU_FILE_CONTENT_RQ rq;
    rq.fileid = rs->fileid;
    rq.timestamp = rs->timestamp;
    rq.userid = m_id;
    rq.len = fread(rq.content,1,_DEF_BUFFER,info.pFile);

    SendData((char*)&rq,sizeof(rq));
}

///获取文件列表
void CKernel::slot_dealGetFileInfotRs(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_GET_FILE_INFO_RS * rs = (STRU_GET_FILE_INFO_RS *)buf;

    if( m_curDir != QString::fromStdString( rs->dir ) ) return;

    //先删除原来的
    m_mainDialog->slot_deleteAllFileInfo();
    //获取元素
    int count = rs->count;
    for( int i = 0 ; i < count ; ++i ){
        FileInfo info;

        info.fileid = rs->fileInfo[i].fileid;
        info.type = QString::fromStdString( rs->fileInfo[i].fileType );
        info.name = QString::fromStdString( rs->fileInfo[i].name);
        info.size = rs->fileInfo[i].size;
        info.time = rs->fileInfo[i].time;

        //插入到控件
        m_mainDialog->slot_insertFileInfo( info );
    }
}

void CKernel::slot_dealFileHeaderRq(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_FILE_HEADER_RQ * rq = (STRU_FILE_HEADER_RQ *)buf;

    //创建文件信息结构体 赋值
    FileInfo info;
    //默认路径 sysPath（不含最后的'/'） + dir + name
    //dir 可能有很多层 需要循环创建目录 todo
    QString tmpDir = QString::fromStdString( rq->dir );  // /NetDisk/111  1.txt
    QStringList dirList = tmpDir.split( "/" ); // 分割函数 NetDisk  111
    QString pathsum = m_sysPath;
    for( QString & node : dirList )
    {
        if( !node.isEmpty() ) {
            pathsum += "/";
            pathsum += node;

            QDir dir;
            if( !dir.exists( pathsum )){
                dir.mkdir( pathsum );
            }
        }
    }

    info.name = QString::fromStdString( rq->fileName );
    info.dir = QString::fromStdString( rq->dir );
    info.absolutePath = QString("%1%2%3").arg(m_sysPath).arg(info.dir).arg(info.name); //默认路径
    info.fileid = rq->fileid;
    info.md5 = QString::fromStdString( rq->md5 );

    info.size = rq->size;
    info.time = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    info.timestamp = rq->timestamp;
    info.type = "file";
    //打开文件
    char pathbuf[1000] = "";
    Utf8ToGB2312(pathbuf,1000,info.absolutePath);
    info.pFile = fopen(pathbuf,"wb");
    if(!info.pFile){
        qDebug()<<"file open fail";
        return;
    }
    //保存下载信息到控件
    m_mainDialog->slot_insertDownloadFile(info);
    //保存map里面
    m_mapTimestampToFileInfo[rq->timestamp] = info;
    //写回复
    STRU_FILE_HEADER_RS rs;
    rs.fileid = rq->fileid;
    rs.result = 1;
    rs.timestamp = rq->timestamp;
    rs.userid = m_id;

    SendData( (char*)&rs , sizeof(rs) );
}

void CKernel::slot_dealFileContentRq(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_FILE_CONTENT_RQ * rq = (STRU_FILE_CONTENT_RQ *)buf;

    //拿到文件信息结构
    if( m_mapTimestampToFileInfo.count( rq->timestamp ) == 0 ) return;

    FileInfo & info = m_mapTimestampToFileInfo[ rq->timestamp ];

    //判断是否暂停
    while( info.isPause )
    {
        //sleep();
        QThread::msleep( 100 );
        //为了避免阻塞窗口线程，影响事件循环 ，加入下面的处理 将信号取出并执行
        QCoreApplication::processEvents( QEventLoop::AllEvents , 100 );
        //避免程序退出一直卡在这里
        if(m_quit) return;
    }

    STRU_FILE_CONTENT_RS rs;
    //写文件
    int len = fwrite( rq->content , 1 , rq->len , info.pFile );
    if( len != rq->len ){
        //不成功 跳回去
        rs.result = 0;
        fseek( info.pFile , -1*len , SEEK_CUR );
    }else{
        //成功 pos+=len
        rs.result = 1;
        info.pos += len;
        //更新进度 todo
        Q_EMIT SIG_updateDownloadFileProgress(rq->timestamp,info.pos );
        //要看 有没有到末尾 是否结束
        if( info.pos >= info.size ){
            //结束 关闭文件 回收
            fclose( info.pFile);
            m_mapTimestampToFileInfo.erase( rq->timestamp );
        }
    }
    //写回复
    rs.fileid = rq->fileid;
    rs.len = rq->len;
    rs.timestamp = rq->timestamp ;
    rs.userid = m_id;
    //发送
    SendData( (char*)&rs ,sizeof(rs) );
}

//新建文件夹回复
void CKernel::slot_dealAddFolderRs(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_ADD_FOLDER_RS * rs = (STRU_ADD_FOLDER_RS *)buf;
    //判断是否成功
    if( rs->result != 1 ) return;
    //先删除原来的
    m_mainDialog->slot_deleteAllFileInfo();
    //更新文件列表
    slot_getCurDirFileList();
}

//快传回复
void CKernel::slot_dealQuickUploadRs(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_QUICK_UPLOAD_RS* rs = (STRU_QUICK_UPLOAD_RS*)buf;
    //获取文件信息
    if( m_mapTimestampToFileInfo.count( rs->timestamp ) == 0 ) return;
    FileInfo & info = m_mapTimestampToFileInfo[rs->timestamp ];
    //关闭文件
    if( info.pFile )
        fclose(info.pFile);
    //写入上传已完成信息
    m_mainDialog->slot_insertUploadComplete( info );
    //发送刷新文件列表
    if( m_curDir == info.dir ) //判断是不是当前目录
    {
        m_mainDialog->slot_deleteAllFileInfo();
        slot_getCurDirFileList();
    }
    //删除节点
    m_mapTimestampToFileInfo.erase( rs->timestamp );
}

void CKernel::slot_dealShareFileRs(unsigned int lSendIP, char *buf, int nlen)
{
     //拆包
    STRU_SHARE_FILE_RS * rs = (STRU_SHARE_FILE_RS *)buf;

    //判断是否成功
    if(rs->result != 1) return;

    //刷新 发获取请求
    slot_getMyShare();
}

void CKernel::slot_dealMyShareRs(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_MY_SHARE_RS * rs = (STRU_MY_SHARE_RS *)buf;
    int count = rs->itemCount;
    // rs->items;
    //遍历 分享文件的信息 添加到控件上面
    m_mainDialog->slot_deleteAllShareInfo();
    for( int i = 0 ; i < count ; ++i){
        m_mainDialog->slot_insertShareFileInfo( rs->items[i].name, rs->items[i].size, rs->items[i].time, rs->items[i].shareLink );
    }
}

void CKernel::slot_dealGetShareRs(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_GET_SHARE_RS * rs = (STRU_GET_SHARE_RS *)buf;
    //根据结果
    if( rs->result == 0 ){
        //错误返回提示
        QMessageBox::about( this->m_mainDialog, "提示" , "获取分享失败");
    }else{
        //正确刷新
        if( QString::fromStdString( rs->dir ) == m_curDir ){
            slot_getCurDirFileList();
        }
    }
}

void CKernel::slot_dealFolderHeadRq(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_FOLDER_HEADER_RQ *rq = (STRU_FOLDER_HEADER_RQ*)buf;
    //rq->dir;
    //rq->fileName;

    //创建目录
    //dir 可能有很多层 需要循环创建目录 todo
    QString tmpDir = QString::fromStdString( rq->dir );  // /NetDisk/111  1.txt
    QStringList dirList = tmpDir.split( "/" ); // 分割函数 NetDisk  111
    QString pathsum = m_sysPath;
    for( QString & node : dirList )
    {
        if( !node.isEmpty() ) {
            pathsum += "/";
            pathsum += node;

            QDir dir;
            if( !dir.exists( pathsum )){
                dir.mkdir( pathsum );
            }
        }
    }
    pathsum += "/";
    pathsum += QString::fromStdString(rq->fileName);
    QDir dir;
    if( !dir.exists( pathsum )){
        dir.mkdir( pathsum );
    }
}

void CKernel::slot_dealDeleteFileRs(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_DELETE_FILE_RS * rs = (STRU_DELETE_FILE_RS * )buf;
    //看是否刷新
    if(rs->result == 1){
        if(QString::fromStdString(rs->dir) == m_curDir){
            m_mainDialog->slot_deleteAllFileInfo();
            slot_getCurDirFileList();
        }
    }
}

void CKernel::slot_getMyShare(){
    STRU_MY_SHARE_RQ rq;
    rq.userid = m_id;

    SendData((char*)&rq,sizeof(rq));
}

void CKernel::slot_getShareByLink(int code, QString dir)
{
     //发请求
    STRU_GET_SHARE_RQ rq;
    string tmpDir = dir.toStdString();
    strcpy( rq.dir , tmpDir.c_str() );
    rq.shareLink = code;
    string time = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss").toStdString();
    strcpy( rq.time , time.c_str() );
    rq.userid = m_id;

    SendData( (char*)&rq , sizeof(rq) );
}

void CKernel::slot_deleteFile(QVector<int> fileidArray, QString dir)
{
    //发请求
    int packlen = sizeof(STRU_DELETE_FILE_RQ) +  fileidArray.size()*sizeof(int);

    STRU_DELETE_FILE_RQ *rq = (STRU_DELETE_FILE_RQ *)malloc(packlen);
    rq->init();
    string strDir = dir.toStdString();
    strcpy( rq->dir , strDir.c_str() );
    rq->fileCount = fileidArray.size();

    rq->userid = m_id;
    for( int i = 0 ; i < rq->fileCount ; ++i ){
        rq->fileidArray[i] = fileidArray[i];
    }

    SendData( (char*)rq , packlen );

    free(rq);
}

void CKernel::slot_setUploadPause(int timestamp, int isPause)
{
    //isPause 1 从正在上传变为暂停 isPause 0 从暂停变为开始继续上传
    //需要找到文件信息结构体
    //map里面有 程序未退出，直接置位
    //map里面没有 证明程序退出的，断点续传，需要走协议
    if(m_mapTimestampToFileInfo.count(timestamp) > 0){
        m_mapTimestampToFileInfo[timestamp].isPause = isPause;
    }else{
        //断点续传 todo
    }
}

void CKernel::slot_setDownloadPause(int timestamp, int isPause)
{
    //isPause 1 从正在下载变为暂停 isPause 0 从暂停变为开始继续下载
    //需要找到文件信息结构体
    //map里面有程序未退出，直接置位
    //map里面没有证明程序退出的，断点续传，需要走协议
    if(m_mapTimestampToFileInfo.count(timestamp) > 0){
        m_mapTimestampToFileInfo[timestamp].isPause = isPause;
    }else{
        //断点续传 todo
    }
}

#ifdef USE_SERVER
void CKernel::slot_dealServerData(unsigned int lSendIP, char *buf, int nlen)
{
    //刚才客户端给服务端发了数据，服务端的处理函数就得处理
    QString s = QString("来自客户端:%1").arg( QString::fromStdString( buf ) );
    QMessageBox::about( NULL , "提示" , s ); //about 阻塞的 模态窗口
    m_tcpServer->SendData(lSendIP,buf,nlen);

    delete[] buf;
}
#endif
