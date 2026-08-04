#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStatusBar>
#include <QtMultimedia/QSoundEffect>
#include <QMessageBox>
#include <QShortcut>
#include <QCloseEvent>
#include <QProcess>
#include <QSystemTrayIcon>
#include <QStyle>
#include <QAction>
#include <QString>
#include <QTimer>
#include <QTime>
#include <QIntValidator>
#include <QBrush>
#include <QPalette>
#include <QSpinBox>
#include <QTextEdit>
#include <QHBoxLayout>
#include <QPushButton>
#include <QToolButton>
#include <QLabel>
#include <QTranslator>
#include <QSettings>
#include "breakwindows.h"
#include "declensionSpinBox.h"
#include "screentimetracker.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent * event) override;

signals:
    void breakTime(int breakMin);

private slots:
    void startTimer();

    void on_pb_start_stop_clicked();

    void on_pb_reset_clicked();

    void on_pb_dataBase_clicked();

    void on_pb_language_clicked();
    void applyLanguage(const QString &langCode);

    void breaktimefunc();

    void stopSignal(bool timeStop);

    void trayIconActivated(QSystemTrayIcon::ActivationReason reason);
    void setTrayIconActions();
    void showTrayIcon();

protected:
    void changeEvent(QEvent *event) override; // для обработки LanguageChange

private:
    Ui::MainWindow *ui;
    QSoundEffect *notification;
    QMenu *trayIconMenu;
    QAction *restoreAction;
    QAction *quitAction;
    QSystemTrayIcon *trayIcon;
    breakWindows *breaktime;
    screentimetracker *timetracker;
    screentimetracker *statsWindow = nullptr;
    QTimer *timerDown;
    QTime time_updown;
    QTextEdit *te_repeats;
    declensionSpinBox *sb_repeats;
    QTextEdit *te_work_time;
    QSpinBox *sb_work_time;
    QTextEdit *te_break_time;
    QSpinBox *sb_break_time;
    QPushButton *pb_start_stop;
    QPushButton *pb_reset;
    QToolButton *pb_dataBase;
    // QPushButton *pb_stats;
    QLabel *lb_planner;
    QLabel *lb_time;
    QLabel *lb_msgStatusBar;
    QWidget *central_widget;
    QWidget *styleForTeSb;
    QWidget *styleForBtns;
    QHBoxLayout *lo_buttons_h;
    QVBoxLayout* lo_widgetsBorder;
    QFont sizeText;
    QString todo;
    QString toolTipText;
    QString toolTipTextInReset;
    bool running;
    bool soundPlayed;
    int min;
    int currentCycle = 0;
    int breakMins;
    int countTime;

    QToolButton *pb_language;
    QString currentLang;
    QTranslator *translator;
};
#endif // MAINWINDOW_H
