#ifndef CHATPAGE_H
#define CHATPAGE_H

#include <QDialog>
#include "userdata.h"

namespace Ui {
class ChatPage;
}

class ChatPage : public QDialog
{
    Q_OBJECT

public:
    explicit ChatPage(QWidget *parent = nullptr);
    ~ChatPage();
    void SetUserInfo(std::shared_ptr<UserInfo> user_info);
    void AppendChatMsg(std::shared_ptr<TextChatData> msg);

private:
    Ui::ChatPage *ui;
    std::shared_ptr<UserInfo> _user_info;

protected:
    void paintEvent(QPaintEvent *event);
private slots:
    void on_send_btn_clicked();
    // void on_receive_btn_clicked();
signals:
    void sig_append_send_chat_msg(std::shared_ptr<TextChatData> msg);
};

#endif // CHATPAGE_H
