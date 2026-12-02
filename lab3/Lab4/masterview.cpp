#include "masterview.h"
#include "./ui_masterview.h"
#include "idatabase.h"

MasterView::MasterView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MasterView)
{
    ui->setupUi(this);

    this->setWindowFlag(Qt::FramelessWindowHint);

    goLoginView();

    IDatabase::getInstance();
}

MasterView::~MasterView()
{
    delete ui;
}

void MasterView::goLoginView()
{
    loginView = new LoginView(this);

    pushWidgetToStackView(loginView);
    connect(loginView,&LoginView::loginSuccess,this,&MasterView::goWelcomeView);
}

void MasterView::goWelcomeView()
{
    welcomeView = new WelcomeView(this);

    pushWidgetToStackView(welcomeView);
    connect(welcomeView,&WelcomeView::goDoctorView,this,&MasterView::goDoctorView);
    connect(welcomeView,&WelcomeView::goDepartmentView,this,&MasterView::goDepartmentView);
    connect(welcomeView,&WelcomeView::goPatientView,this,&MasterView::goPatientView);
}

void MasterView::goDoctorView()
{
    doctorView = new DoctorView(this);

    pushWidgetToStackView(doctorView);
}

void MasterView::goDepartmentView()
{
    departmentView = new DepartmentView(this);

    pushWidgetToStackView(departmentView);
}

void MasterView::goPatientEditView(int rowNo)
{
    patientEditView = new PatientEditView(this, rowNo);

    pushWidgetToStackView(patientEditView);
    connect(patientEditView,&PatientEditView::goPreviousView,this,&MasterView::goPreviousView);
}

void MasterView::goPatientView()
{
    patientView = new PatientView(this);

    pushWidgetToStackView(patientView);
    connect(patientView,&PatientView::goPatientEditView,this,&MasterView::goPatientEditView);
}

void MasterView::goPreviousView()
{
    int count = ui->stackedWidget->count();
    if (count <= 1) // 没有上一页可返回
        return;

    QWidget *currentWidget = ui->stackedWidget->currentWidget();

    ui->stackedWidget->setCurrentIndex(count - 2);
    ui->labelTitle->setText(ui->stackedWidget->currentWidget()->windowTitle());

    ui->stackedWidget->removeWidget(currentWidget);
    currentWidget->deleteLater();
}

void MasterView::pushWidgetToStackView(QWidget *widget)
{

    ui->stackedWidget->addWidget(widget);
    int count = ui->stackedWidget->count();
    ui->stackedWidget->setCurrentIndex(count - 1); // 总是显示最新加入的View
    ui->labelTitle->setText(widget->windowTitle());
}

void MasterView::on_btnBack_clicked()
{
    goPreviousView();
}


void MasterView::on_stackedWidget_currentChanged(int arg1)
{
    // 用当前索引而不是 count 判断：goPreviousView 中先切页再删除旧页面，
    // 切页瞬间旧页面还在栈里，count 会比实际页数多 1
    ui->btnBack->setEnabled(arg1 > 0);

    QString title = ui->stackedWidget->currentWidget()->windowTitle();
    if (title == "欢迎") {
        ui->btnLogout->setEnabled(true);
        ui->btnBack->setEnabled(false);
    } else
        ui->btnLogout->setEnabled(false);

}


void MasterView::on_btnLogout_clicked()
{
    goPreviousView();
}

