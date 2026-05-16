#include "findsuccessdlg.h"
#include "ui_findsuccessdlg.h"
#include <QDir>
#include <QShowEvent>
#include <QEvent>
#include "applyfriend.h"

FindSuccessDlg::FindSuccessDlg(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::FindSuccessDlg)
    , _parent(parent)
    , _topLevel(nullptr)
{
    ui->setupUi(this);
    setWindowTitle("添加");
    setWindowFlags(windowFlags() | Qt::FramelessWindowHint | Qt::Tool);
    this->setObjectName("FindSuccessDlg");

    ui->head_lb->setScaledContents(true);
    QString app_path = QCoreApplication::applicationDirPath();
    QString pix_path = QDir::toNativeSeparators(app_path +
                                                QDir::separator() + "static"+QDir::separator()+"kun.jpg");
    QPixmap head_pix(pix_path);
    if(!head_pix.isNull()){
        head_pix = head_pix.scaled(55, 55, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        ui->head_lb->setPixmap(head_pix);
    }
    ui->add_friend_btn->SetState("normal","hover","press");
}

FindSuccessDlg::~FindSuccessDlg()
{
    if(_topLevel){
        _topLevel->removeEventFilter(this);
    }
    delete ui;
}

void FindSuccessDlg::SetSearchInfo(std::shared_ptr<SearchInfo> si)
{
    ui->name_lb->setText(si->_name);
    _si = si;
}

void FindSuccessDlg::on_add_friend_btn_clicked()
{
    //添加好友界面弹出
    this->hide();
    //弹出加好友界面
    auto applyFriend = new ApplyFriend(_parent);
    applyFriend->SetSearchInfo(_si);
    applyFriend->setModal(true);
    applyFriend->show();
}

void FindSuccessDlg::updatePosition()
{
    QWidget *top = parentWidget();
    while(top && top->parentWidget()){
        top = top->parentWidget();
    }
    if(top){
        QPoint center = top->mapToGlobal(top->rect().center());
        move(center.x() - width() / 2, center.y() - height() / 2);
    }
}

void FindSuccessDlg::showEvent(QShowEvent *event)
{
    QDialog::showEvent(event);

    QWidget *top = parentWidget();
    while(top && top->parentWidget()){
        top = top->parentWidget();
    }

    if(top && top != _topLevel){
        if(_topLevel){
            _topLevel->removeEventFilter(this);
        }
        _topLevel = top;
        _topLevel->installEventFilter(this);
    }

    updatePosition();
}

bool FindSuccessDlg::eventFilter(QObject *obj, QEvent *event)
{
    if(obj == _topLevel && event->type() == QEvent::Move){
        updatePosition();
    }
    return QDialog::eventFilter(obj, event);
}