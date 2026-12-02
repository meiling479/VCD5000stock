#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFile>
#include <QTextStream>
#include <QDesktopServices>
#include <QUrl>
#include <QFileInfo>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->tableparts->clearSelection();
    ui->tableparts->verticalHeader()->setVisible(false);
    ui->tableparts->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableparts->setFocusPolicy(Qt::NoFocus);
    ui->tableparts->setSelectionMode(QAbstractItemView::NoSelection);

    QStringList headers = {"部品No", "在庫数", "5101", "5102", "5103", "5104", "使用数", "残数"};
    ui->tableparts->setColumnCount(headers.size());
    ui->tableparts->setHorizontalHeaderLabels(headers);

    loadPartsCsv();

    calculateParts(ui->spin5101->value(),
                   ui->spin5102->value(),
                   ui->spin5103->value(),
                   ui->spin5104->value());
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::calculateParts(int qty5101, int qty5102, int qty5103, int qty5104)
{
    for (int row = 0; row < ui->tableparts->rowCount(); row++)
    {
        int use5101 = ui->tableparts->item(row, 2)->text().toInt();
        int use5102 = ui->tableparts->item(row, 3)->text().toInt();
        int use5103 = ui->tableparts->item(row, 4)->text().toInt();
        int use5104 = ui->tableparts->item(row, 5)->text().toInt();
        int total = use5101 * qty5101 + use5102 * qty5102 + use5103 * qty5103 + use5104 * qty5104;
        int stock = ui->tableparts->item(row, 1)->text().toInt();
        int remain = stock - total;
        ui->tableparts->setItem(row, 6, new QTableWidgetItem(QString::number(total)));
        ui->tableparts->setItem(row, 7, new QTableWidgetItem(QString::number(remain)));

        QTableWidgetItem *item = ui->tableparts->item(row, 7);
        if (remain < 0)
        {
            item->setBackground(Qt::gray);
        }
        else
        {
            item->setBackground(Qt::white);
        }
    }
}

void MainWindow::on_btnCalc_clicked()
{
    calculateParts(ui->spin5101->value(),
                   ui->spin5102->value(),
                   ui->spin5103->value(),
                   ui->spin5104->value());
}

void MainWindow::on_btnUpdateStock_clicked()
{
    for (int row = 0; row < ui->tableparts->rowCount(); row++)
    {
        int stock = ui->tableparts->item(row, 1)->text().toInt();
        int used = ui->tableparts->item(row, 6)->text().toInt();
        int newStock = stock - used;
        ui->tableparts->setItem(row, 1, new QTableWidgetItem(QString::number(newStock)));
    }
    savePartsCsv();
}

void MainWindow::savePartsCsv()
{
    QFile file("parts.csv");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;
    QTextStream out(&file);
    out.setEncoding(QStringConverter::System);

    //ヘッダ保存
    for (int col = 0; col < ui->tableparts->columnCount(); ++col)
    {
        out << ui->tableparts->horizontalHeaderItem(col)->text();
        if (col < ui->tableparts->columnCount() -1)
            out << ",";
    }
    out << "\n";

    //データ保存
    for (int row = 0; row < ui->tableparts->rowCount(); ++row)
    {
        for (int col = 0; col < ui->tableparts->columnCount(); ++col)
        {
            QTableWidgetItem *item = ui->tableparts->item(row, col);
            out << (item ? item->text() : "");
            if (col < ui->tableparts->columnCount() -1)
                out << ",";
        }
        out << "\n";
    }
    file.close();

}

void MainWindow::openCsv()
{
    QString fileName = "parts.csv";
    if (QFileInfo::exists(fileName))
    {
        QDesktopServices::openUrl(QUrl::fromLocalFile(QFileInfo(fileName).absoluteFilePath()));
    }
}
void MainWindow::on_btnOpenCsv_clicked()
{
    openCsv();
}

void MainWindow::loadPartsCsv()
{
    QFile file("parts.csv");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;
    QTextStream in(&file);
    in.setEncoding(QStringConverter::System);

    //ヘッダ行を飛ばして読む
    in.readLine();
    ui->tableparts->setRowCount(0);
    int row = 0;
    while (!in.atEnd())
    {
        QString line = in.readLine();
        QStringList cols = line.split(",");
        ui->tableparts->insertRow(row);

        for (int col = 0; col < cols.size(); ++col)
        {
            ui->tableparts->setItem(row, col, new QTableWidgetItem(cols[col]));
        }
        row++;
    }
    file.close();
}