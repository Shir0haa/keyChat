#include "friendlabel.h"
#include "ui_friendlabel.h"
#include <QDebug>

FriendLabel::FriendLabel(QWidget *parent) :
    QFrame(parent),
    ui(new Ui::FriendLabel)
{
    ui->setupUi(this);
    ui->close_lb->SetState("normal","hover","pressed",
                           "selected_normal","selected_hover","selected_pressed");
    connect(ui->close_lb, &ClickedLabel::clicked, this, &FriendLabel::slot_close);
}

FriendLabel::~FriendLabel()
{
    delete ui;
}

void FriendLabel::SetText(QString text)
{
    _text = text;
    ui->tip_lb->setText(_text);
    ui->tip_lb->adjustSize();

    QFontMetrics fontMetrics(ui->tip_lb->font());
    auto textWidth = fontMetrics.width(ui->tip_lb->text());
    auto textHeight = fontMetrics.height();

    int closeWidth = ui->close_wid->minimumWidth();
    int layoutSpacing = layout()->spacing();
    int layoutLeftMargin = layout()->contentsMargins().left();
    int layoutRightMargin = layout()->contentsMargins().right();

    this->setFixedWidth(textWidth + closeWidth + layoutSpacing + layoutLeftMargin + layoutRightMargin + 8);
    int labelHeight = qMax(textHeight + 6, ui->close_wid->minimumHeight());
    this->setFixedHeight(labelHeight);

    _width = this->width();
    _height = this->height();
}

int FriendLabel::Width()
{
    return _width;
}

int FriendLabel::Height()
{
    return _height;
}

QString FriendLabel::Text()
{
    return _text;
}

void FriendLabel::slot_close()
{
    emit sig_close(_text);
}