#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Apple Dark Theme inspired QSS
    a.setStyleSheet(R"(
        /* Global Style */
        QWidget {
            background-color: #2b2b2b;
            color: #ffffff;
            font-family: 'Segoe UI', 'Roboto', sans-serif;
            font-size: 10pt;
        }

        /* Buttons */
        QPushButton {
            background-color: #3b8ed0;
            color: white;
            border: none;
            padding: 8px 16px;
            border-radius: 5px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #327ac0;
        }
        QPushButton:pressed {
            background-color: #28639b;
        }

        /* Input Fields */
        QLineEdit, QSpinBox, QDoubleSpinBox {
            background-color: #3e3e3e;
            border: 1px solid #555555;
            border-radius: 4px;
            padding: 4px;
            color: #ffffff;
        }
        QLineEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus {
            border: 1px solid #3b8ed0;
        }

        /* Tables */
        QTableWidget {
            background-color: #333333;
            alternate-background-color: #3d3d3d;
            border: 1px solid #555555;
            gridline-color: #555555;
            selection-background-color: #3b8ed0;
            selection-color: white;
        }
        QHeaderView::section {
            background-color: #252525;
            color: #dddddd;
            padding: 5px;
            border: 1px solid #555555;
        }

        /* Radio Buttons */
        QRadioButton {
            spacing: 5px;
        }
        QRadioButton::indicator {
            width: 15px;
            height: 15px;
        }
        QRadioButton::indicator:unchecked {
            border: 1px solid #777777;
            border-radius: 7px;
            background: #3e3e3e;
        }
        QRadioButton::indicator:checked {
            border: 1px solid #3b8ed0;
            border-radius: 7px;
            background: #3b8ed0;
        }

        /* GroupBox */
        QGroupBox {
            border: 1px solid #555555;
            border-radius: 5px;
            margin-top: 10px;
            padding-top: 15px;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            subcontrol-position: top left;
            padding: 0 5px;
            color: #aaaaaa;
        }
    )");

    MainWindow w;
    w.show();
    return a.exec();
}
