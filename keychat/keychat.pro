QT += widgets core gui network

CONFIG += c++17

# DESTDIR = ./bin

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    adduseritem.cpp \
    applyfriend.cpp \
    applyfrienditem.cpp \
    applyfriendlist.cpp \
    applyfriendpage.cpp \
    authenfriend.cpp \
    bubbleframe.cpp \
    chatdialog.cpp \
    chatitembase.cpp \
    chatpage.cpp \
    chatuserlist.cpp \
    chatuserwid.cpp \
    chatview.cpp \
    clickedbtn.cpp \
    clickedlabel.cpp \
    clickedoncelabel.cpp \
    contactuserlist.cpp \
    conuseritem.cpp \
    customizeedit.cpp \
    findfaildlg.cpp \
    findsuccessdlg.cpp \
    friendinfopage.cpp \
    friendlabel.cpp \
    global.cpp \
    grouptipitem.cpp \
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
    searchlist.cpp \
    statewidget.cpp \
    tcpmgr.cpp \
    textbubble.cpp \
    timerbtn.cpp \
    userdata.cpp \
    usermgr.cpp

HEADERS += \
    adduseritem.h \
    applyfriend.h \
    applyfrienditem.h \
    applyfriendlist.h \
    applyfriendpage.h \
    authenfriend.h \
    bubbleframe.h \
    chatdialog.h \
    chatitembase.h \
    chatpage.h \
    chatuserlist.h \
    chatuserwid.h \
    chatview.h \
    clickedbtn.h \
    clickedlabel.h \
    clickedoncelabel.h \
    contactuserlist.h \
    conuseritem.h \
    customizeedit.h \
    findfaildlg.h \
    findsuccessdlg.h \
    friendinfopage.h \
    friendlabel.h \
    global.h \
    grouptipitem.h \
    httpmgr.h \
    listitembase.h \
    loadingdlg.h \
    logindialog.h \
    mainwindow.h \
    messagetextedit.h \
    picturebubble.h \
    registerdialog.h \
    resetdialog.h \
    searchlist.h \
    singleton.h \
    statewidget.h \
    tcpmgr.h \
    textbubble.h \
    timerbtn.h \
    userdata.h \
    usermgr.h

FORMS += \
    adduseritem.ui \
    applyfriend.ui \
    applyfrienditem.ui \
    applyfriendpage.ui \
    authenfriend.ui \
    chatdialog.ui \
    chatpage.ui \
    chatuserwid.ui \
    conuseritem.ui \
    findfaildlg.ui \
    findsuccessdlg.ui \
    friendinfopage.ui \
    friendlabel.ui \
    grouptipitem.ui \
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

# # 自动复制配置文件到可执行文件输出目录
# win32 {
#     CONFIG(debug, debug|release) {
#         DEST_DIR = $$OUT_PWD/debug
#     } else {
#         DEST_DIR = $$OUT_PWD/release
#     }

#     SRC_FILE = $$PWD/config.ini
#     DST_FILE = $$DEST_DIR/config.ini

#     # 将路径中的正斜杠转换为反斜杠（Windows 兼容）
#     SRC_FILE_WIN = $$replace(SRC_FILE, /, \\)
#     DST_FILE_WIN = $$replace(DST_FILE, /, \\)

#     # 使用双引号包裹路径，并执行 copy 命令
#     QMAKE_POST_LINK += copy /Y \"$$SRC_FILE_WIN\" \"$$DST_FILE_WIN\"

# # 首先，定义static文件夹的路径
#    StaticDir = $${PWD}/static
#    # 将路径中的"/"替换为"\"
#    StaticDir = $$replace(StaticDir, /, \\)
#    #message($${StaticDir})
#    # 使用xcopy命令拷贝文件夹，/E表示拷贝子目录及其内容，包括空目录。/I表示如果目标不存在则创建目录。/Y表示覆盖现有文件而不提示。
#     QMAKE_POST_LINK += xcopy /Y /E /I \"$$StaticDir\" \"$$DEST_DIR\\static\\\"
# }

# 统一配置 debug 和 release 模式
CONFIG(debug, debug|release) {
    DESTDIR = $$OUT_PWD/bin/debug
} else {
    DESTDIR = $$OUT_PWD/bin/release
}

win32-msvc*:QMAKE_CXXFLAGS += /wd"4819" /utf-8

win32 {
    # 将路径中的正斜杠替换为反斜杠，以兼容 Windows 命令行
    WIN_PWD = $$replace(PWD, /, \\)
    WIN_OUT = $$replace(DESTDIR, /, \\)

    # 核心修复：
    # 1. 目标路径的引号前绝对不能有 \，否则会引发 cmd 的转义 bug
    # 2. 使用 $$escape_expand(\\n\\t) 代替 &&，生成规范的 Makefile 多行命令
    QMAKE_POST_LINK += if not exist "$$WIN_OUT" mkdir "$$WIN_OUT" $$escape_expand(\\n\\t)
    QMAKE_POST_LINK += copy /Y "$$WIN_PWD\\config.ini" "$$WIN_OUT" $$escape_expand(\\n\\t)
    QMAKE_POST_LINK += xcopy /Y /E /I "$$WIN_PWD\\static" "$$WIN_OUT\\static"
}
# message("OUT_PWD: $$OUT_PWD")
# message("DEST_DIR: $$DEST_DIR")
# message("SRC_FILE: $$SRC_FILE")
# message("DST_FILE: $$DST_FILE")