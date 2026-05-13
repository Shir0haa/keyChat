QT += widgets core gui network

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    bubbleframe.cpp \
    chatdialog.cpp \
    chatitembase.cpp \
    chatpage.cpp \
    chatuserlist.cpp \
    chatuserwid.cpp \
    chatview.cpp \
    clickedbtn.cpp \
    clickedlabel.cpp \
    customizeedit.cpp \
    global.cpp \
    httpmgr.cpp \
    listitembase.cpp \
    loadingdlg.cpp \
    logindialog.cpp \
    main.cpp \
    mainwindow.cpp \
    messagetextedit.cpp \
    picturebubble.cpp \
    registerdialog.cpp \
    resetdialog.cpp \
    tcpmgr.cpp \
    textbubble.cpp \
    timerbtn.cpp \
    usermgr.cpp

HEADERS += \
    bubbleframe.h \
    chatdialog.h \
    chatitembase.h \
    chatpage.h \
    chatuserlist.h \
    chatuserwid.h \
    chatview.h \
    clickedbtn.h \
    clickedlabel.h \
    customizeedit.h \
    global.h \
    httpmgr.h \
    listitembase.h \
    loadingdlg.h \
    logindialog.h \
    mainwindow.h \
    messagetextedit.h \
    picturebubble.h \
    registerdialog.h \
    resetdialog.h \
    singleton.h \
    tcpmgr.h \
    textbubble.h \
    timerbtn.h \
    usermgr.h

FORMS += \
    chatdialog.ui \
    chatdialog.ui \
    chatpage.ui \
    chatuserwid.ui \
    loadingdlg.ui \
    logindialog.ui \
    mainwindow.ui \
    registerdialog.ui \
    resetdialog.ui



# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    rc.qrc

DISTFILES += \
    config.ini

# 自动复制配置文件到可执行文件输出目录
win32 {
    CONFIG(debug, debug|release) {
        DEST_DIR = $$OUT_PWD/debug
    } else {
        DEST_DIR = $$OUT_PWD/release
    }

    SRC_FILE = $$PWD/config.ini
    DST_FILE = $$DEST_DIR/config.ini

    # 将路径中的正斜杠转换为反斜杠（Windows 兼容）
    SRC_FILE_WIN = $$replace(SRC_FILE, /, \\)
    DST_FILE_WIN = $$replace(DST_FILE, /, \\)

    # 使用双引号包裹路径，并执行 copy 命令
    QMAKE_POST_LINK += copy /Y \"$$SRC_FILE_WIN\" \"$$DST_FILE_WIN\"
}

# message("OUT_PWD: $$OUT_PWD")
# message("DEST_DIR: $$DEST_DIR")
# message("SRC_FILE: $$SRC_FILE")
# message("DST_FILE: $$DST_FILE")