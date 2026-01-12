#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "functions.h"
#include "took.h"

#include <QApplication>
#include <QWidget>
#include <QPushButton>
#include <QPropertyAnimation>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTextEdit>
#include <QListWidget>
#include <QLabel>
#include <QTimer>
#include <QPixmap>
#include <QMediaPlayer>
#include <QWindowStateChangeEvent>
#include <QEvent>
#define NOCRYPT
#define NOGDI
#include <windows.h> // Or other WinAPI files
#undef NOCRYPT
#undef NOGDI



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    Functions *func = new Functions;
    ui->setupUi(this);
    ui->listWidget->hide();
    func->createJsonFile();
    func->createJsonFileT();
    QLabel *pint = new QLabel(this);
    QPixmap Dad("Untitled.png");
    pint->setPixmap(Dad);
    pint->setScaledContents(true);
    pint->move(350, 80);
    pint->resize(300, 360);
    pint->show();
    func->initializeTimerFile(0);
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::on_pushButton_3_clicked);
    timer->start(1);
    ui->pushButton_3->hide();
        QPushButton *TimerButton = new QPushButton("Timer", this);
        TimerButton->setGeometry(0, 0, 350, 30);
        QPushButton *AppsListsButton = new QPushButton("EditAppsLists", this);
        AppsListsButton->setGeometry(0, 30, 350, 30);
        QPushButton *TaskButton = new QPushButton("Tasks", this);
        TaskButton->setGeometry(0, 60, 350, 30);

        QTextEdit *timertimelimit = new QTextEdit(this);
        timertimelimit->setGeometry(0, 30, 250, 30);
        timertimelimit->setText(QString::number(func->readTimerValue()));
        MainWindow::Timer = func->readTimerValue()*60*1000;
        timertimelimit->hide();
        QLabel *min = new QLabel("min.", this);
        min->setGeometry(0, 30, 50, 30);
        min->hide();
        QPushButton *button2 = new QPushButton("Change time", this);
        button2->setGeometry(0, 60, 300, 30);
        button2->hide();

        QTextEdit *Task = new QTextEdit(this);
        Task->setGeometry(0, 30, 300, 30);
        Task->hide();


        QListWidget *whiteList = new QListWidget(this);
        whiteList->setGeometry(30, 0, 150, 200);
        whiteList->hide();
        whiteList->clear();
        auto elementsw = func->getAllElementsInListT("white");
        int i1 = 0;
        for (const auto& str : elementsw) {
            whiteList->addItem(QString::fromStdString(str));
            std::cout << "Added item to list: " << str << std::endl;
            i1++;
        }
        QListWidget *blackList = new QListWidget(this);
        blackList->setGeometry(30, 0, 150, 200);
        blackList->hide();
        blackList->clear();
        auto elementsb = func->getAllElementsInList("black");
        int i2 = 0;
        for (const auto& str : elementsb) {
            blackList->addItem(QString::fromStdString(str));
            std::cout << "Added item to list: " << str << std::endl;
            i2++;
        }

        QListWidget *TList = new QListWidget(this);
        TList->setGeometry(30, 0, 300, 200);
        TList->hide();
        TList->clear();
        if(MainWindow::GameMode){
            TList->clear();
            ui->listWidget->clear();
            auto elements = func->getAllElementsInListT("game");
            int i = 0;
            for (const auto& str : elements) {
                TList->addItem(QString::fromStdString(str));
                ui->listWidget->addItem(QString::fromStdString(str));
                std::cout << "Added item to list: " << str << std::endl;
                i++;
            }
            std::cout << "Total items added: " << i << std::endl;
        }else{
            TList->clear();
            ui->listWidget->clear();
            auto elements = func->getAllElementsInListT("work");
            int i = 0;
            for (const auto& str : elements) {
                TList->addItem(QString::fromStdString(str));
                ui->listWidget->addItem(QString::fromStdString(str));
                std::cout << "Added item to list: " << str << std::endl;
                i++;
            }
            std::cout << "Total items added: " << i << std::endl;
        }

        QPushButton *AddW = new QPushButton("Add", this);
        AddW->setGeometry(0, 60, 75, 30);
        AddW->hide();
        QPushButton *DelW = new QPushButton("Del", this);
        DelW->setGeometry(0, 60, 75, 30);
        DelW->hide();
        QPushButton *AddB = new QPushButton("Add", this);
        AddB->setGeometry(0, 60, 75, 30);
        AddB->hide();
        QPushButton *DelB = new QPushButton("Del", this);
        DelB->setGeometry(0, 60, 75, 30);
        DelB->hide();

        QPushButton *AddT = new QPushButton("Add", this);
        AddT->setGeometry(0, 60, 150, 30);
        AddT->hide();
        QPushButton *DelT = new QPushButton("Del", this);
        DelT->setGeometry(0, 60, 150, 30);
        DelT->hide();

        QLabel *labelW = new QLabel("WorkApps List", this);
        labelW->setGeometry(0, 60, 150, 30);
        labelW->hide();
        QLabel *labelB = new QLabel("GameApps List", this);
        labelB->setGeometry(0, 60, 150, 30);
        labelB->hide();

        QLabel *labelT = new QLabel("Work Tasks List", this);
        labelT->setGeometry(0, 60, 300, 30);
        labelT->hide();


        // Animation for button slide out
        QPropertyAnimation *anim1 = new QPropertyAnimation(timertimelimit, "pos");
        anim1->setDuration(500);
        anim1->setStartValue(QPoint(0, 30));
        anim1->setEndValue(QPoint(50, 30));
        QPropertyAnimation *anim2 = new QPropertyAnimation(button2, "pos");
        anim2->setDuration(500);
        anim2->setStartValue(QPoint(0, 60));
        anim2->setEndValue(QPoint(50, 60));
        QPropertyAnimation *animM = new QPropertyAnimation(min, "pos");
        animM->setDuration(500);
        animM->setStartValue(QPoint(300, 0));
        animM->setEndValue(QPoint(300, 30));

        QPropertyAnimation *animtoA = new QPropertyAnimation(AppsListsButton, "pos");
        animtoA->setDuration(500);
        animtoA->setStartValue(QPoint(0, 30));
        animtoA->setEndValue(QPoint(0, 90));
        QPropertyAnimation *animbackA = new QPropertyAnimation(AppsListsButton, "pos");
        animbackA->setDuration(500);
        animbackA->setStartValue(QPoint(0, 90));
        animbackA->setEndValue(QPoint(0, 30));




        // When the main button is clicked
        connect(TimerButton, &QPushButton::clicked, this, [=]() {
            QPoint pos = AppsListsButton->pos();
            qDebug() << pos;
            QString pointString = QString("%1, %2").arg(pos.x()).arg(pos.y());
            if (button2->isHidden() && pointString == "0, 30") {
                QPoint pos = TaskButton->pos();
                QPropertyAnimation *animToAT = new QPropertyAnimation(TaskButton, "pos");
                animToAT->setDuration(500);
                animToAT->setStartValue(QPoint(0, pos.y()));
                animToAT->setEndValue(QPoint(0, pos.y()+60));
                animtoA->start();
                animToAT->start();
                // Show buttons
                timertimelimit->show();
                button2->show();
                min->show();
                // Start animation
                anim1->start();
                anim2->start();
                animM->start();

            } else {
                QPoint pos = TaskButton->pos();
                QPropertyAnimation *animBackAT = new QPropertyAnimation(TaskButton, "pos");
                animBackAT->setDuration(500);
                animBackAT->setStartValue(QPoint(0, pos.y()));
                animBackAT->setEndValue(QPoint(0, pos.y()-60));
                // Hide buttons if they were already shown
                timertimelimit->hide();
                button2->hide();
                min->hide();
                animbackA->start();
                animBackAT->start();
            }
            }
                );
        connect(AppsListsButton, &QPushButton::clicked, this, [=]() {
            if (whiteList->isHidden()) {
                bool sdvig = button2->isHidden();
                whiteList->show();
                blackList->show();
                AddW->show();
                AddB->show();
                DelW->show();
                DelB->show();
                labelW->show();
                labelB->show();
                // Start animation
                QPoint pos = AppsListsButton->pos();
                QPropertyAnimation *animListW = new QPropertyAnimation(whiteList, "pos");
                animListW->setDuration(500);
                animListW->setStartValue(QPoint(50, pos.y()));
                animListW->setEndValue(QPoint(50, pos.y()+90));
                QPropertyAnimation *animListB = new QPropertyAnimation(blackList, "pos");
                animListB->setDuration(500);
                animListB->setStartValue(QPoint(200, pos.y()));
                animListB->setEndValue(QPoint(200, pos.y()+90));
                animListB->start();
                animListW->start();

                QPropertyAnimation *animtoAT1 = new QPropertyAnimation(TaskButton, "pos");
                animtoAT1->setDuration(500);
                animtoAT1->setStartValue(QPoint(0, pos.y()+30));
                animtoAT1->setEndValue(QPoint(0, pos.y()+290));

                QPropertyAnimation *animButtAW = new QPropertyAnimation(AddW, "pos");
                animButtAW->setDuration(500);
                animButtAW->setStartValue(QPoint(50, pos.y()));
                animButtAW->setEndValue(QPoint(50, pos.y()+60));
                QPropertyAnimation *animButtDW = new QPropertyAnimation(DelW, "pos");
                animButtDW->setDuration(500);
                animButtDW->setStartValue(QPoint(125, pos.y()));
                animButtDW->setEndValue(QPoint(125, pos.y()+60));
                QPropertyAnimation *animButtAB = new QPropertyAnimation(AddB, "pos");
                animButtAB->setDuration(500);
                animButtAB->setStartValue(QPoint(200, pos.y()));
                animButtAB->setEndValue(QPoint(200, pos.y()+60));
                QPropertyAnimation *animButtDB = new QPropertyAnimation(DelB, "pos");
                animButtDB->setDuration(500);
                animButtDB->setStartValue(QPoint(275, pos.y()));
                animButtDB->setEndValue(QPoint(275, pos.y()+60));

                QPropertyAnimation *animLabelW = new QPropertyAnimation(labelW, "pos");
                animLabelW->setDuration(500);
                animLabelW->setStartValue(QPoint(50, pos.y()));
                animLabelW->setEndValue(QPoint(50, pos.y()+30));
                QPropertyAnimation *animLabelB = new QPropertyAnimation(labelB, "pos");
                animLabelB->setDuration(500);
                animLabelB->setStartValue(QPoint(200, pos.y()));
                animLabelB->setEndValue(QPoint(200, pos.y()+30));

                animListB->start();
                animListW->start();
                animButtAW->start();
                animButtDW->start();
                animButtAB->start();
                animButtDB->start();
                animLabelW->start();
                animLabelB->start();
                animtoAT1->start();

            } else {
                // Hide buttons if they were already shown
                QPoint pos = AppsListsButton->pos();
                QPropertyAnimation *animBackAT1 = new QPropertyAnimation(TaskButton, "pos");
                animBackAT1->setDuration(500);
                animBackAT1->setStartValue(QPoint(0, pos.y()+290));
                animBackAT1->setEndValue(QPoint(0, pos.y()+30));
                animBackAT1->start();
                whiteList->hide();
                blackList->hide();
                AddW->hide();
                AddB->hide();
                DelW->hide();
                DelB->hide();
                labelW->hide();
                labelB->hide();
            }
        }
                );


        connect(TaskButton, &QPushButton::clicked, this, [=]() {
            QPoint pos = TaskButton->pos();
            qDebug() << pos;
            QString pointString = QString("%1, %2").arg(pos.x()).arg(pos.y());
            if (AddT->isHidden()) {
                TList->show();
                AddT->show();
                DelT->show();
                labelT->show();
                Task->show();
                QPropertyAnimation *animListT = new QPropertyAnimation(TList, "pos");
                animListT->setDuration(500);
                animListT->setStartValue(QPoint(50, pos.y()));
                animListT->setEndValue(QPoint(50, pos.y()+120));
                QPropertyAnimation *animButtAT = new QPropertyAnimation(AddT, "pos");
                animButtAT->setDuration(500);
                animButtAT->setStartValue(QPoint(50, pos.y()));
                animButtAT->setEndValue(QPoint(50, pos.y()+90));
                QPropertyAnimation *animButtDT = new QPropertyAnimation(DelT, "pos");
                animButtDT->setDuration(500);
                animButtDT->setStartValue(QPoint(200, pos.y()));
                animButtDT->setEndValue(QPoint(200, pos.y()+90));
                QPropertyAnimation *animLabelT = new QPropertyAnimation(labelT, "pos");
                animLabelT->setDuration(500);
                animLabelT->setStartValue(QPoint(50, pos.y()));
                animLabelT->setEndValue(QPoint(50, pos.y()+30));
                QPropertyAnimation *animEditText = new QPropertyAnimation(Task, "pos");
                animEditText->setDuration(500);
                animEditText->setStartValue(QPoint(50, pos.y()));
                animEditText->setEndValue(QPoint(50, pos.y()+60));

                animListT->start();
                animButtAT->start();
                animButtDT->start();
                animLabelT->start();
                animEditText->start();


            } else {
                TList->hide();
                AddT->hide();
                DelT->hide();
                labelT->hide();
                Task->hide();

            }
        }
                );


        connect(ui->pushButton_6, &QPushButton::clicked, this, [=](){
            if(MainWindow::Tasks2){
                pint->show();
            }
            else{
                pint->hide();
            }
        });

        connect(ui->pushButton_5, &QPushButton::clicked, this, [=](){
            if(MainWindow::GameMode){
                TList->clear();
                ui->listWidget->clear();
                auto elements = func->getAllElementsInListT("game");
                int i = 0;
                for (const auto& str : elements) {
                    TList->addItem(QString::fromStdString(str));
                    ui->listWidget->addItem(QString::fromStdString(str));
                    std::cout << "Added item to list: " << str << std::endl;
                    i++;
                }
                std::cout << "Total items added: " << i << std::endl;
            }else{
                TList->clear();
                ui->listWidget->clear();
                auto elements = func->getAllElementsInListT("work");
                int i = 0;
                for (const auto& str : elements) {
                    TList->addItem(QString::fromStdString(str));
                    ui->listWidget->addItem(QString::fromStdString(str));
                    std::cout << "Added item to list: " << str << std::endl;
                    i++;
                }
                std::cout << "Total items added: " << i << std::endl;
            }
        });




        connect(button2, &QPushButton::clicked, this, [=](){
            MainWindow::Timer = (timertimelimit->toPlainText()).toInt();
            func->updateTimerValue(MainWindow::Timer);
            MainWindow::Timer = (timertimelimit->toPlainText()).toInt()*1000*60;
        });





        connect(AddW, &QPushButton::clicked, this, [=]() {
            bool a = true;
            bool b = false;
            std::cout<<"Lol3";
            std::string App = " ";
            while (a or b){
                b = func->GetActiveWindowProcess() != "MainWindow";
                if(b && a){
                    a = false;
                }
                if(func->checkElementInList(App) == "Element not found in the lists" && App != "MainWindow"  && App != "Nothing" && App != " " ){
                    func->addElementToList(App, "white");
                }
                App = func->GetActiveWindowProcess();
            }
            whiteList->clear();
            auto elements = func->getAllElementsInList("white");
            int i = 0;
            for (const auto& str : elements) {
                whiteList->addItem(QString::fromStdString(str));
                std::cout << "Added item to list: " << str << std::endl;
                i++;
            }
            std::cout << "Total items added: " << i << std::endl;
        }
                );
        connect(AddB, &QPushButton::clicked, this, [=]() {
            bool a = true;
            bool b = false;
            std::cout<<"Lol3";
            std::string App = " ";
            while (a or b){
                b = func->GetActiveWindowProcess() != "MainWindow";
                if(b && a){
                    a = false;
                }
                if(func->checkElementInList(App) == "Element not found in the lists" && App != "MainWindow"  && App != "Nothing" && App != " " ){
                    func->addElementToList(App, "black");
                }
                App = func->GetActiveWindowProcess();
            }
            blackList->clear();
            auto elements = func->getAllElementsInList("black");
            int i = 0;
            for (const auto& str : elements) {
                blackList->addItem(QString::fromStdString(str));
                std::cout << "Added item to list: " << str << std::endl;
                i++;
            }
        }
                );

        connect(whiteList, &QListWidget::itemClicked, this, [=](QListWidgetItem *item) {
            MainWindow::WValue = item->text();
        });
        connect(DelW, &QPushButton::clicked, this, [=]() {
            func->removeElementFromList(WValue.toStdString(), "white");
            whiteList->clear();
            auto elements = func->getAllElementsInList("white");
            int i = 0;
            for (const auto& str : elements) {
                whiteList->addItem(QString::fromStdString(str));
                std::cout << "Added item to list: " << str << std::endl;
                i++;
            }
        }
                );
        connect(blackList, &QListWidget::itemClicked, this, [=](QListWidgetItem *item) {
            MainWindow::BValue = item->text();
        });
        connect(DelB, &QPushButton::clicked, this, [=]() {
            func->removeElementFromList(BValue.toStdString(), "black");
            blackList->clear();
            auto elements = func->getAllElementsInList("black");
            int i = 0;
            for (const auto& str : elements) {
                blackList->addItem(QString::fromStdString(str));
                std::cout << "Added item to list: " << str << std::endl;
                i++;
            }
        }
                );



        connect(AddT, &QPushButton::clicked, this, [=]() {
            std::cout<<"Lol3";
            TList->clear();
            ui->listWidget->clear();
            if(Task->toPlainText() != ""){
                if(MainWindow::GameMode){
                    TList->clear();
                    ui->listWidget->clear();
                    func->addElementToListT((Task->toPlainText()).toStdString(), "game");
                    auto elements = func->getAllElementsInListT("game");
                    int i = 0;
                    for (const auto& str : elements) {
                        TList->addItem(QString::fromStdString(str));
                        ui->listWidget->addItem(QString::fromStdString(str));
                        std::cout << "Added item to list: " << str << std::endl;
                        i++;
                    }
                    std::cout << "Total items added: " << i << std::endl;
                }else{
                    TList->clear();
                    ui->listWidget->clear();
                    func->addElementToListT((Task->toPlainText()).toStdString(), "work");
                    auto elements = func->getAllElementsInListT("work");
                    int i = 0;
                    for (const auto& str : elements) {
                        TList->addItem(QString::fromStdString(str));
                        ui->listWidget->addItem(QString::fromStdString(str));
                        std::cout << "Added item to list: " << str << std::endl;
                        i++;
                    }
                    std::cout << "Total items added: " << i << std::endl;
                }
            }else{

            }
        }
                );

        connect(TList, &QListWidget::itemClicked, this, [=](QListWidgetItem *item) {
            MainWindow::TValue = item->text();
        });
        connect(DelT, &QPushButton::clicked, this, [=]() {
            func->removeElementFromListT(TValue.toStdString(), "white");
            TList->clear();
            ui->listWidget->clear();
            if(MainWindow::GameMode){
                TList->clear();
                ui->listWidget->clear();
                func->removeElementFromListT(TValue.toStdString(), "game");
                auto elements = func->getAllElementsInListT("game");
                int i = 0;
                for (const auto& str : elements) {
                    TList->addItem(QString::fromStdString(str));
                    ui->listWidget->addItem(QString::fromStdString(str));
                    std::cout << "Added item to list: " << str << std::endl;
                    i++;
                }
                std::cout << "Total items added: " << i << std::endl;
            }else{
                TList->clear();
                ui->listWidget->clear();
                func->removeElementFromListT(TValue.toStdString(), "work");
                auto elements = func->getAllElementsInListT("work");
                int i = 0;
                for (const auto& str : elements) {
                    TList->addItem(QString::fromStdString(str));
                    ui->listWidget->addItem(QString::fromStdString(str));
                    std::cout << "Added item to list: " << str << std::endl;
                    i++;
                }
                std::cout << "Total items added: " << i << std::endl;
            }
        }
                );




        ui->label->setStyleSheet("font-size: 45px;");
        ui->pushButton->setStyleSheet("font-size: 30px;");
        ui->pushButton_2->setStyleSheet("font-size: 30px;");
        ui->pushButton_4->setStyleSheet("font-size: 30px;");
        ui->label->setText(QString::fromStdString(func->convertMilliseconds(time)));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::updateValue(int value)
{

}



void MainWindow::on_pushButton_3_clicked()
{
    Functions *func = new Functions;
    if (QGuiApplication::applicationState() != Qt::ApplicationActive) {
        showMinimized(); // Minimize window
    }
    if(MainWindow::play){
        int r =0;
        if(kostil){
            r =func->calculateMillisecondsElapsed(pasttime);
            time+=r;
        }
        pasttime = func->getCurrentTime();
        kostil = true;
        if(GameMode == false){
            if(MainWindow::TimeSpent>=Timer){
                Took *took = new Took();
                took->show();
                MainWindow::play = false;
            }
            if(func->checkElementInList(func->GetActiveWindowProcess())!="Element found in the white list"){
                MainWindow::TimeSpent+=r;
            }else{
                TimeSpent= 0;
            }
        }else{
            if(MainWindow::TimeSpent>=Timer){
                Took *took = new Took();
                took->show();
                MainWindow::play = false;
            }
            MainWindow::TimeSpent+=r;
        }
        ui->label->setText(QString::fromStdString(func->convertMilliseconds(time)));
    }else{
        pasttime = func->getCurrentTime();
    }
}



void MainWindow::on_pushButton_clicked()
{
    MainWindow::play = true;
}


void MainWindow::on_pushButton_2_clicked()
{
    MainWindow::play = false;
}


void MainWindow::on_pushButton_4_clicked()
{
    Functions *func = new Functions;
    MainWindow::time = 0;
    MainWindow::TimeSpent = 0;
    MainWindow::play = false;
    ui->label->setText(QString::fromStdString(func->convertMilliseconds(time)));
    on_pushButton_3_clicked();
}



void MainWindow::on_pushButton_5_clicked()
{
    if(MainWindow::GameMode == false){
        MainWindow::GameMode = true;
        ui->pushButton_5->setText("off");
    }
    else{
        MainWindow::GameMode = false;
        ui->pushButton_5->setText("on");
    }

}


void MainWindow::on_pushButton_6_clicked()
{
    if(ui->listWidget->isHidden()){
        ui->listWidget->show();
        ui->pushButton_6->setText("off");
        MainWindow::Tasks2 = false;
    }else{
        ui->listWidget->hide();
        ui->pushButton_6->setText("on");
        MainWindow::Tasks2 = true;
    }

}

