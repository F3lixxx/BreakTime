#ifndef DECLENSIONSPINBOX_H
#define DECLENSIONSPINBOX_H
#include <QSpinBox>
#include <QLineEdit>
#include <QStringList>
#include <QEvent>
#include <functional>
#include <utility>

class declensionSpinBox : public QSpinBox
{
    Q_OBJECT

public:
    /* declensionSpinBox(QWidget *parent = nullptr) : QSpinBox(parent) {}
    void setWordForms(const QStringList &forms) {
        // forms должен быть размером 3: ["минута", "минуты", "минут"]
        wordForms = forms;
    }



protected:
    QString textFromValue(int value) const override {
        QString word;

        int lastTwo = value % 100;
        int lastDigit = value % 10;

        if (lastTwo >= 11 && lastTwo <= 14) {
            word = wordForms.value(2, ""); // форма "минут"
        } else if (lastDigit == 0 || lastDigit == 1) {
            word = wordForms.value(0, ""); // форма "раз"
        } else if (lastDigit >= 2 && lastDigit <= 4) {
            word = wordForms.value(1, ""); // форма "минуты"
        } else {
            word = wordForms.value(2, "");
        }

        return QString("%1 %2").arg(value).arg(word);
    }*/
    explicit declensionSpinBox(QWidget *parent = nullptr) : QSpinBox(parent)
    {
        connect(this, &QSpinBox::valueChanged, this, &declensionSpinBox::updateSuffix);
    }

    void setWordForms(std::function<QString(int)> forms){
        wordForms = std::move(forms);
        updateSuffix();
    }

    QLineEdit *getLineEdit() const {
        return QSpinBox::lineEdit();
    }

protected:
    void changeEvent(QEvent *event) override {
        QSpinBox::changeEvent(event);

        if(event->type() == QEvent::LanguageChange){
            updateSuffix();
        }
    }

private:
    QLineEdit *edit;

    std::function<QString(int)> wordForms;

    void updateSuffix(){
        if(wordForms){
            setSuffix(" " + wordForms(value()));
        }
    }
};
#endif // DECLENSIONSPINBOX_H
