#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

    void calculateParts(int qty5101, int qty5102, int qty5103, int qty5104);

private slots:
    void on_btnCalc_clicked();
    void on_btnUpdateStock_clicked();
    void on_btnOpenCsv_clicked();

private:
    Ui::MainWindow *ui;
    void savePartsCsv();
    void openCsv();
    void loadPartsCsv();
};
#endif // MAINWINDOW_H
