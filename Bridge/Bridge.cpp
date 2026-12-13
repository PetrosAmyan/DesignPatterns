#include <iostream>
#include <memory>
#include <string>


class MessageSender {
public:

    virtual ~MessageSender() = default;

    virtual void send(const std::string& text) const = 0;

};



class EmailSender : public MessageSender {
		public:
    void send(const std::string& text) const override {
				std::cout << "Email send " << text << '\n';
    }
};


class SmsSender : public MessageSender {
		public:
    void send(const std::string& text) const override {
        std::cout << "Sms sender  " << text << '\n';
    }
};

// The "what": notification type. The sender is the bridge between the two.
class Notification {
		public:
    explicit Notification(std::shared_ptr<MessageSender> sender)
        : sender_(std::move(sender)) {}

    virtual ~Notification() = default;

    virtual void notify(const std::string& message) const = 0;

		protected:

    std::shared_ptr<MessageSender> sender_;

};

class RegularNotification : public Notification {

		public:

    using Notification::Notification;

    void notify(const std::string& message) const override {
        sender_->send(message);
    }
};


class UrgentNotification : public Notification {

		public:

    using Notification::Notification;

    void notify(const std::string& message) const override {
        sender_->send("Urgent notification " + message);
    }

};

int main() {

    auto email = std::make_shared<EmailSender>();

    auto sms = std::make_shared<SmsSender>();

    RegularNotification regularEmail(email);

    UrgentNotification urgentSms(sms);

    regularEmail.notify("Meeting time is 10:00");

    urgentSms.notify("Server is down");

}
