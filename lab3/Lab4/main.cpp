#include "masterview.h"

#include <QApplication>
#include <QIcon>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setWindowIcon(QIcon(":/icons/local_hospital.svg"));
    a.setStyleSheet(R"(
        QWidget {
            background-color: #F8FAFC;
            color: #1E293B;
            font-family: "Microsoft YaHei UI", "Segoe UI", sans-serif;
            font-size: 13px;
        }
        QLabel#labelTitle {
            font-size: 16px;
            font-weight: 600;
            color: #0F172A;
        }
        QPushButton {
            background-color: #FFFFFF;
            color: #334155;
            border: 1px solid #CBD5E1;
            border-radius: 6px;
            padding: 6px 14px;
            min-height: 20px;
            font-weight: 500;
        }
        QPushButton:hover {
            background-color: #F1F5F9;
            border-color: #94A3B8;
        }
        QPushButton:pressed {
            background-color: #E2E8F0;
        }
        QPushButton:disabled {
            background-color: #F1F5F9;
            color: #94A3B8;
            border-color: #E2E8F0;
        }
        QPushButton[variant="primary"] {
            background-color: #2563EB;
            color: #FFFFFF;
            border: 1px solid #2563EB;
        }
        QPushButton[variant="primary"]:hover {
            background-color: #1D4ED8;
            border-color: #1D4ED8;
        }
        QPushButton[variant="primary"]:pressed {
            background-color: #1E40AF;
        }
        QPushButton[variant="danger"] {
            background-color: #FEF2F2;
            color: #DC2626;
            border: 1px solid #FCA5A5;
        }
        QPushButton[variant="danger"]:hover {
            background-color: #FEE2E2;
            border-color: #F87171;
        }
        QPushButton[variant="card"] {
            background-color: #FFFFFF;
            color: #1E293B;
            border: 1px solid #E2E8F0;
            border-radius: 10px;
            font-size: 15px;
            font-weight: 600;
            padding: 12px 20px;
        }
        QPushButton[variant="card"]:hover {
            background-color: #EFF6FF;
            border-color: #2563EB;
            color: #1D4ED8;
        }
        QLineEdit, QComboBox, QSpinBox, QDateEdit {
            background-color: #FFFFFF;
            border: 1px solid #CBD5E1;
            border-radius: 6px;
            padding: 5px 10px;
            min-height: 20px;
        }
        QLineEdit:focus, QComboBox:focus, QSpinBox:focus, QDateEdit:focus {
            border-color: #2563EB;
        }
        QLineEdit[readOnly="true"] {
            background-color: #F1F5F9;
            color: #64748B;
            border: 1px dashed #CBD5E1;
        }
        QTableView {
            background-color: #FFFFFF;
            alternate-background-color: #F8FAFC;
            border: 1px solid #E2E8F0;
            border-radius: 6px;
            gridline-color: #E2E8F0;
            selection-background-color: #DBEAFE;
            selection-color: #1E293B;
        }
        QHeaderView::section {
            background-color: #F1F5F9;
            color: #334155;
            font-weight: 600;
            padding: 6px 8px;
            border: none;
            border-bottom: 1px solid #CBD5E1;
            border-right: 1px solid #E2E8F0;
        }
    )");

    MasterView w;
    w.show();
    return QApplication::exec();
}
