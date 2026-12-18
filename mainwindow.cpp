#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , time_updown(0,0,0)
{
    ui->setupUi(this);
    this->setWindowTitle("Break Time");
    this -> setTrayIconActions();
    this -> showTrayIcon();
    min = 0;
    breakMins = 0;
    countTime = 0;
    soundPlayed = false;
    running = false;
    notification = new QSoundEffect(this);
    // statusBar = new QStatusBar(this);
    timerDown = new QTimer(this);
    lb_planner = new QLabel(this);
    lb_time = new QLabel(this);
    lb_msgStatusBar = new QLabel(this);
    te_repeats = new QTextEdit(this);
    sb_repeats = new declensionSpinBox(this);
    te_work_time = new QTextEdit(this);
    sb_work_time = new QSpinBox(this);
    te_break_time = new QTextEdit(this);
    sb_break_time = new QSpinBox(this);
    pb_start_stop = new QPushButton(this);
    pb_reset = new QPushButton(this);
    pb_dataBase = new QToolButton(this);
    central_widget = new QWidget(this); //центральный виджет
    lo_widgetsBorder = new QVBoxLayout();
    lo_buttons_h = new QHBoxLayout(); //Четвёртый горизонтальный layout (кнопки)
    timetracker = new screentimetracker(this);

    //

    pb_language = new QToolButton(this);
    pb_language->setObjectName("pb_language");
    pb_language->setText(currentLang == "ru" ? "EN" : "RU");
    // pb_language->setText("EN"); // будет показывать язык, НА который можно переключиться
    pb_language->setToolTip(tr("Переключить язык"));
    pb_language->setAutoRaise(true);
    pb_language->setCursor(Qt::PointingHandCursor);


    connect(pb_language, &QToolButton::clicked, this, &MainWindow::on_pb_language_clicked);

    //

    //контейнер с виджетами
    auto makePairWidget = [&](QTextEdit *te, QSpinBox *sb, const QString& name ){
        QWidget *pairWidget = new QWidget(this);
        pairWidget->setObjectName(name);
        QHBoxLayout *pairLayout = new QHBoxLayout();
        pairLayout->addWidget(te);
        te->setFixedSize(400, 40);
        pairLayout->addWidget(sb);
        pairWidget->setLayout(pairLayout);
        return pairWidget;
    };
    //конец

    //Настройка Оповещения
    notification->setSource(QUrl("qrc:/qss/notification.wav"));
    //Конец настройки

    //Сеты имени для виджетов
    central_widget->setObjectName("central_widget");

    pb_start_stop->setObjectName("pb_start_stop");
    pb_reset->setObjectName("pb_reset");
    pb_dataBase->setObjectName("pb_database");
    pb_dataBase->setIcon(QIcon(":/styles/qss/stats.png"));
    pb_dataBase->setIconSize(QSize(30, 30));
    pb_dataBase->setToolTip(tr("Экранное время"));
    pb_dataBase->setAutoRaise(true); // убирает рамку кнопки, пока на неё не наведёшься — выглядит как иконка, а не кнопка
    pb_dataBase->setCursor(Qt::PointingHandCursor);

    lb_planner->setObjectName("lb_planner");
    lb_time->setObjectName("lb_time");
    lb_msgStatusBar->setObjectName("lb_msgStatusBar");
    te_repeats->setObjectName("te_repeats");
    sb_repeats->setObjectName("sb_repeats");
    te_work_time->setObjectName("te_work_time");
    sb_work_time->setObjectName("sb_work_time");
    te_break_time->setObjectName("te_break_time");
    sb_break_time->setObjectName("sb_break_time");
    lo_buttons_h->setObjectName("lo_buttons_h");

    //Добавление виджетов
    lo_widgetsBorder->addWidget(lb_planner);
    QWidget* repeatsPair = makePairWidget(te_repeats, sb_repeats, "pairRepeats"); // название виджетов
    QWidget* workTimePair = makePairWidget(te_work_time, sb_work_time, "pairWorkTime"); // название виджетов
    QWidget* breakTimePair = makePairWidget(te_break_time, sb_break_time, "pairBreakTime"); // название виджетов

    // Добавляем их в основной лэйаут с бордерами
    lo_widgetsBorder->addWidget(repeatsPair);
    lo_widgetsBorder->addWidget(workTimePair);
    lo_widgetsBorder->addWidget(breakTimePair);
    lo_widgetsBorder->addWidget(lb_time);

    //добавление кнопок
    lo_buttons_h->addWidget(pb_start_stop);
    lo_buttons_h->addWidget(pb_reset);
    lo_buttons_h->addWidget(pb_dataBase);
    lo_buttons_h->addWidget(pb_language);
    lo_widgetsBorder->addLayout(lo_buttons_h);

    //добавление статусбара и настройка
    // statusBar->addWidget(lb_msgStatusBar);
    ui->statusBar->addWidget(lb_msgStatusBar);
    //конец
    central_widget->setLayout(lo_widgetsBorder); // засетование к основному виджету
    setCentralWidget(central_widget);
    //Конец добавления виджетов

    //Настройка виджетов повторения
    repeatsPair->setMinimumHeight(50);
    repeatsPair->setMaximumHeight(70);
    te_repeats->setReadOnly(true);
    te_repeats->setFontPointSize(18);
    te_repeats->setText(tr("Количество перерывов: "));
    te_repeats->setAlignment(Qt::AlignCenter);
    te_repeats->setMinimumHeight(50);
    te_repeats->setMaximumHeight(50);

    sb_repeats->setFixedSize(120, 50);
    // sb_repeats->setWordForms({tr("раз"),
    //                           tr("раза"),
    //                           tr("раз")});
    sb_repeats->setRange(1, 1440);
    sb_repeats->setWordForms({tr("%n раз(а)", nullptr, sb_repeats->value())});
    QLineEdit *le_edit = sb_repeats->getlineEdit();
    if(le_edit){
        le_edit->setReadOnly(true);
    }
    sb_repeats->setMinimumHeight(50);
    sb_repeats->setMaximumHeight(50);
    //Конец настройки

    //Настройка виджетов время работы
    workTimePair->setMinimumHeight(50);
    workTimePair->setMaximumHeight(70);
    te_work_time->setReadOnly(true);
    te_work_time->setFontPointSize(18);
    te_work_time->setText(tr("Время работы: "));
    te_work_time->setAlignment(Qt::AlignCenter);
    te_work_time->setMinimumHeight(50);
    te_work_time->setMaximumHeight(50);

    sb_work_time->setFixedSize(120, 50);
    sb_work_time->setSuffix(tr("мин"));
    sb_work_time->setRange(1, 60);
    sb_work_time->setSingleStep(1);
    sb_work_time->setMinimumHeight(50);
    sb_work_time->setMaximumHeight(50);
    //Конец настройки

    //Настройка виджетов время перерыва
    breakTimePair->setMinimumHeight(50);
    breakTimePair->setMaximumHeight(70);
    te_break_time->setReadOnly(true);
    te_break_time->setFontPointSize(18);
    te_break_time->setText(tr("Время перерыва: "));
    te_break_time->setAlignment(Qt::AlignCenter);
    te_break_time->setMinimumHeight(50);
    te_break_time->setMaximumHeight(50);

    sb_break_time->setFixedSize(120, 50);
    sb_break_time->setSuffix(tr("мин"));
    sb_break_time->setRange(1, 60);
    sb_break_time->setSingleStep(1);
    sb_break_time->setMinimumHeight(50);
    sb_break_time->setMaximumHeight(50);
    //Конец настройки

    //Настройка виджетов главной надписи и времени
    lb_planner->setText(tr("Планировщик работы"));
    lb_planner->setAlignment(Qt::AlignCenter);
    lb_planner->setMaximumHeight(50);
    lb_time->setText("00:00");
    lb_time->setAlignment(Qt::AlignCenter);
    lb_time->setMaximumHeight(50);
    //Конец Настройки

    //Настройка виджетов кнопок
    pb_start_stop->setText(tr("Старт"));
    pb_reset->setText(tr("Сброс"));
    // pb_dataBase->setText("Активность программ");
    //Конец настройки

    //настройка запуска времени и открытие нового окна
    breaktime = new breakWindows;
    connect(timerDown, SIGNAL(timeout()), this, SLOT(startTimer()));
    connect(pb_start_stop, &QPushButton::clicked, this, &MainWindow::on_pb_start_stop_clicked);
    connect(pb_reset, &QPushButton::clicked, this, &MainWindow::on_pb_reset_clicked);
    connect(pb_dataBase, &QPushButton::clicked, this, &MainWindow::on_pb_dataBase_clicked);
    connect(this, &MainWindow::breakTime, breaktime, &breakWindows::timeforBreak);
    connect(breaktime, &breakWindows::timebreakstop, this, &MainWindow::stopSignal);

    QSettings settings("F3lixxx", "BreakTime");
    applyLanguage(settings.value("language", "ru").toString());
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_pb_language_clicked()
{
    applyLanguage(currentLang == "ru" ? "en" : "ru");
}

void MainWindow::applyLanguage(const QString &langCode)
{
/*    static QTranslator *translator = nullptr;

    if (translator) {
        qApp->removeTranslator(translator);
        delete translator;
        translator = nullptr;
    }

    if (langCode != "ru") { // для русского перевод не нужен — это язык по умолчанию в коде
        translator = new QTranslator(qApp);
        bool loaded = translator->load(":/translations/BreakTime_" + langCode + ".qm");
        qDebug() << "Загрузка перевода" << langCode << "результат:" << loaded;
        if (translator->load(":/translations/BreakTime_" + langCode + ".qm")) {
            qApp->installTranslator(translator);
            bool installed = qApp->installTranslator(translator);
            qDebug() << "Установка транслятора:" << installed;
        } else {
            qDebug() << "Не удалось загрузить перевод для языка:" << langCode;
        }
    }

    // Обновляем текст кнопки — показываем язык, на который МОЖНО переключиться
    pb_language->setText(langCode == "ru" ? "EN" : "RU");*/

        if (langCode == currentLang) {
            pb_language->setText(currentLang == "ru" ? "EN" : "RU");
            return;
        }

        if (langCode == "en") {
            if (!translator.load(":/translations/BreakTime_en.qm")) {
                qWarning() << "Ошибка загрузки перевода";
                return;
            }

            if (!qApp->installTranslator(&translator)) {
                qWarning() << "Ошибка установки переводчика";
                return;
            }
        }
        else {
            qApp->removeTranslator(&translator);
        }

        currentLang = langCode;

        pb_language->setText(currentLang == "ru" ? "EN" : "RU");

        QSettings settings("F3lixxx", "BreakTime");
        settings.setValue("language", currentLang);

        qDebug() << "Установлен язык:" << currentLang;
}


void MainWindow::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange) {
        // Переприменяем все строки — раз твой UI создаётся программно (не через .ui для MainWindow),
        // нужно вручную обновить каждый текст
        lb_planner->setText(tr("Планировщик работы"));
        te_repeats->setText(tr("Количество перерывов: "));
        te_work_time->setText(tr("Время работы: "));
        te_break_time->setText(tr("Время перерыва: "));
        sb_work_time->setSuffix(tr("мин"));
        sb_break_time->setSuffix(tr("мин"));

        sb_repeats->setWordForms({tr("раз"),
                                  tr("раза"),
                                  tr("раз")
        });
        pb_reset->setText(tr("Сброс"));

        if (running) {
            pb_start_stop->setText(tr("Пауза"));
        } else {
            pb_start_stop->setText(tr("Старт"));
        }
    }
    QMainWindow::changeEvent(event);
}


void MainWindow::closeEvent(QCloseEvent * event)
{
    if(trayIcon->isVisible()){
        event->ignore();
        this->hide();
    }
}

void MainWindow::trayIconActivated(QSystemTrayIcon::ActivationReason reason)
{
    switch (reason)
    {
    case QSystemTrayIcon::Trigger:
    case QSystemTrayIcon::DoubleClick:
        this->show();
        break;
    default:
        break;
    }
}

void MainWindow::setTrayIconActions()
{
    // Setting actions...
    restoreAction = new QAction(tr("Восстановить"), this);
    quitAction = new QAction(tr("Выход"), this);

    // Connecting actions to slots...
    connect (restoreAction, SIGNAL(triggered()), this, SLOT(showNormal()));
    connect (quitAction, SIGNAL(triggered()), qApp, SLOT(quit()));

    // Setting system tray's icon menu...
    trayIconMenu = new QMenu(this);
    trayIconMenu -> addAction (restoreAction);
    trayIconMenu -> addAction (quitAction);
}

void MainWindow::showTrayIcon()
{
    // Создаём экземпляр класса и задаём его свойства
    toolTipText = QString(tr("Break Time\nНастройте таймер!"));
    trayIcon = new QSystemTrayIcon(this);
    QIcon trayImg(":/styles/qss/BreakTime.ico");
    trayIcon->setIcon(trayImg);
    trayIcon->setContextMenu(trayIconMenu);
    trayIcon->setToolTip(toolTipText);

    // Подключаем обработчик клика по иконке
    connect(trayIcon, SIGNAL(activated(QSystemTrayIcon::ActivationReason)), this, SLOT(trayIconActivated(QSystemTrayIcon::ActivationReason)));

    // Выводим значок...
    trayIcon->show();
}

void MainWindow::startTimer()
{
    toolTipText = QString(tr("Break Time\nОсталось времени до перерыва: %1")).arg(time_updown.toString("mm:ss"));

    if (time_updown == QTime(0, 0, 0)) {
        timerDown->stop();
        breaktimefunc();
        pb_start_stop->setText(tr("Старт"));
        pb_reset->isActiveWindow();
        sb_repeats->setEnabled(true);
        sb_work_time->setEnabled(true);
        sb_break_time->setEnabled(true);
        pb_start_stop->setEnabled(true);
        return;
    }
    if(time_updown == QTime(0,0,5) && !soundPlayed){
        notification->setVolume(0.5);
        notification->play();
        soundPlayed = true;
    }

    soundPlayed = false;

    pb_start_stop->setText(tr("Пауза"));
    // Уменьшаем время на одну секунду
    time_updown = time_updown.addSecs(-1);
    lb_time->setText(time_updown.toString("mm:ss"));
    running = true;

    trayIcon->setToolTip(toolTipText);
    //блок кнопок и лэйблов для редактирования
    sb_repeats->setEnabled(false);
    sb_work_time->setEnabled(false);
    sb_break_time->setEnabled(false);
}

void MainWindow::on_pb_start_stop_clicked()
{
    min = sb_work_time->value();
    breakMins = sb_break_time->value();
    countTime = sb_repeats->value();

    if(running){
        timerDown->stop();
        pb_start_stop->setText(tr("Продолжить"));
        QString toolTipText = QString(tr("Break Time\nТаймер на паузе"));
        trayIcon->setToolTip(toolTipText);
        running = false;
    } else {
        // Если таймер еще не был запущен — инициализируем
        if (time_updown == QTime(0, 0, 0)) {
            ui->statusBar->showMessage(tr("Редактирование отключено! нажмите 'Сброс' что бы настроить заново таймер"), 5000);
            time_updown = QTime(0, min, 0);
        }
        timerDown->start(1000);
        running = true;
    }
}

void MainWindow::breaktimefunc()
{
    if (!breaktime) {
        breaktime = new breakWindows(); // Создаем, если нет
        // Переподключаем сигналы, если создали заново
        connect(this, &MainWindow::breakTime, breaktime, &breakWindows::timeforBreak);
        connect(breaktime, &breakWindows::timebreakstop, this, &MainWindow::stopSignal);
    }
    emit breakTime(breakMins); //Открытие окна с перерывом
}

void MainWindow::stopSignal(bool timeStop) // Настройка циклов перерыва
{
    currentCycle++;

    if (currentCycle < countTime) {
        // запускаем следующий рабочий сеанс
        time_updown = QTime(0, min, 0);  // min уже задан в on_pb_start
        lb_time->setText(time_updown.toString("mm:ss"));
        timerDown->start(1000);
    } else {
        this->show();
        QMessageBox::information(this, tr("Информация"), tr("Все циклы завершены, при необходимости настройте программу заново!"), QMessageBox::Ok);
        currentCycle = 0;  // сбрасываем на будущее
        sb_repeats->setEnabled(true);
        sb_work_time->setEnabled(true);
        sb_break_time->setEnabled(true);
    }
}

void MainWindow::on_pb_reset_clicked()
{
    time_updown = QTime(0, 0, 0);
    timerDown->stop();
    lb_time->setText("00:00");
    sb_repeats->setEnabled(true);
    sb_work_time->setEnabled(true);
    sb_break_time->setEnabled(true);
    pb_start_stop->setEnabled(true);
    pb_start_stop->setText(tr("Старт"));
    toolTipTextInReset = QString(tr("Break Time\nТаймер сброшен, настройте и запустите таймер!"));
    trayIcon->setToolTip(toolTipTextInReset);
    running = false;
    ui->statusBar->showMessage(tr("Таймер сброшен! Настройте его сначала!"), 3000);
}

void MainWindow::on_pb_dataBase_clicked()
{
    timetracker->show();
}
