#ifndef PATIENTVIEW_H
#define PATIENTVIEW_H

#include <QWidget>

namespace Ui {
class PatientView;
}

class PatientView : public QWidget
{
    Q_OBJECT

public:
    explicit PatientView(QWidget *parent = nullptr);
    ~PatientView();

signals:
    void goPatientEditView();

private slots:
    void on_btnSearch_clicked();

    void on_btnAdd_clicked();

private:
    Ui::PatientView *ui;
};

#endif // PATIENTVIEW_H
