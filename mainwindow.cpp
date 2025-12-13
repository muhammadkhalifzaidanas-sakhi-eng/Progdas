#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QPixmap>
#include<QLocale>
#include <QMessageBox>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->textNota->setReadOnly(true);

    QPixmap pix1(":/resources/IMG/Background.png");
    ui->GambarBintang->setPixmap(
        pix1.scaled(
            ui->GambarBintang->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
            )
        );
    QPixmap pix2(":/resources/IMG/Apantah.png");
    ui->background2->setPixmap(
        pix2.scaled(
            ui->background2->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
            )
        );

    QPixmap pix3(":/resources/IMG/Apantah.png");
    ui->Background3->setPixmap(
        pix3.scaled(
            ui->Background3->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
            )
        );

    QPixmap pix4(":/resources/IMG/Apantah.png");
    ui->Background4->setPixmap(
        pix4.scaled(
            ui->Background4->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
            )
        );
    QPixmap pix5(":/resources/IMG/2.png");
    ui->Background5->setPixmap(
        pix4.scaled(
            ui->Background5->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
            )
        );




    connect(ui->pushButton_15, &QPushButton::clicked,
            this, &MainWindow::on_pushButton_15_clicked);

    connect(ui->NextButtonSelected, &QPushButton::clicked,
            this, &MainWindow::on_NextButtonSelected_clicked);

    connect(ui->pushButton_17, &QPushButton::clicked,
            this, &MainWindow::on_pushButton_17_clicked);

    MenuItem m1 = {"Nasi Ayam Geprek", 15000, 0};
    MenuItem m2 = {"Beef Tempura", 18000, 0};
    MenuItem m3 = {"Air Mineral", 3000, 0};
    MenuItem m4 = {"Teh", 5000, 0};

    pesanan.append(m1);
    pesanan.append(m2);
    pesanan.append(m3);
    pesanan.append(m4);
}


MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::tampilkanNota()
{
        QString nama = ui->nameLine->text();
        QString payment = ui->comboBox->currentText();
        QString orderType = ui->comboBox_2->currentText();
        int nominalBayar = ui->nominalLine->text().toInt();

        QString nota;

        nota += "========================================\n";
        nota += "               MEAL CORNER              \n";
        nota += "========================================\n";

        nota += QString("Nama         : %1\n").arg(nama);
        nota += QString("Tipe Pesanan : %1\n").arg(orderType);
        nota += "----------------------------------------\n";

        QLocale lokal("id_ID");
        int totalAkhir = 0;

        for (const MenuItem &m : pesanan)
        {
            if (m.jumlah > 0)
            {
                // Format item: Nama Item xJumlah (19 karakter) | Harga (16 karakter, rata kanan)
                QString itemDesc = QString("%1 x%2").arg(m.nama).arg(m.jumlah);
                QString itemPrice = lokal.toString(m.harga * m.jumlah);

                // Menggunakan padding untuk perataan harga
                nota += QString("%1 %2\n")
                            .arg(itemDesc, -20) // Rata kiri, lebar 20
                            .arg("Rp " + itemPrice, 16); // Rata kanan, lebar 16

                totalAkhir += m.harga * m.jumlah;
            }
        }

        int kembalian = nominalBayar - totalAkhir;

        QString totalStr = lokal.toString(totalAkhir);
        QString bayarStr = lokal.toString(nominalBayar);
        QString kembalianStr;

        if (kembalian < 0) {
            kembalianStr = "UANG KURANG (Rp" + lokal.toString(qAbs(kembalian)) + ")";
        } else {
            kembalianStr = lokal.toString(kembalian);
        }

        nota += "========================================\n";

        nota += QString("%1 %2\n")
                    .arg("TOTAL", -20)
                    .arg("Rp " + totalStr, 16);

        nota += QString("Pembayaran   : %1\n").arg(payment);

        nota += QString("%1 %2\n")
                    .arg("NOMINAL BAYAR", -20)
                    .arg("Rp " + bayarStr, 16);

        nota += QString("%1 %2\n")
                    .arg("KEMBALIAN", -20)
                    .arg("Rp " + kembalianStr, 16);

        nota += "             Terima kasih!              \n";
        nota += "========================================\n";

        ui->textNota->setText(nota);
}


void MainWindow::on_MENUBUTTON_clicked()
{
    ui->stackedWidget->setCurrentIndex(5);


}


void MainWindow::on_pushButton_6_clicked()
{
    countMenu1++;
    ui->lcdMenu1->display(countMenu1);
    pesanan[0].jumlah++;

}


void MainWindow::on_pushButton_7_clicked()
{
    if (countMenu1 > 0)
        countMenu1--;

    ui->lcdMenu1->display(countMenu1);
    pesanan[0].jumlah--;
}


void MainWindow::on_pushButton_8_clicked()
{
    countMenu2++;
    ui->lcdMenu2->display(countMenu2);
    pesanan[1].jumlah++;
}


void MainWindow::on_pushButton_11_clicked()
{
    if (countMenu2 > 0)
        countMenu2--;

    ui->lcdMenu2->display(countMenu2);
    pesanan[1].jumlah--;
}


void MainWindow::on_pushButton_9_clicked()
{
    countMenu3++;
    ui->lcdMenu3->display(countMenu3);
    pesanan[2].jumlah++;
}



void MainWindow::on_pushButton_12_clicked()
{
    if (countMenu3 > 0)
        countMenu3--;

    ui->lcdMenu3->display(countMenu3);
    pesanan[2].jumlah--;
}


void MainWindow::on_pushButton_10_clicked()
{
    countMenu4++;
    ui->lcdMenu4->display(countMenu4);
    pesanan[3].jumlah++;
}


void MainWindow::on_pushButton_13_clicked()
{
    if (countMenu4 > 0)
        countMenu4--;

    ui->lcdMenu4->display(countMenu4);
    pesanan[3].jumlah--;
}


void MainWindow::on_Back2_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
}


void MainWindow::on_ViewCartButton_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);

    ui->listWidget->clear();

    QLocale lokal("id_ID");

    for (const MenuItem &m : pesanan)
    {
        if (m.jumlah > 0)
        {
            QString hargaFormat = lokal.toString(m.harga * m.jumlah);

            QString item = QString("%1 x%2  =  Rp %3")
                               .arg(m.nama)
                               .arg(m.jumlah)
                               .arg(hargaFormat);

            ui->listWidget->addItem(item);
        }
    }
    int total = 0;
    for (const MenuItem &m : pesanan)
    {
        total += m.harga * m.jumlah;
    }

    QString totalFormat = lokal.toString(total);
    ui->TOTAL->setText("Rp" + totalFormat);
}

void MainWindow::on_pushButton_15_clicked()
{
    ui->stackedWidget->setCurrentIndex(5);
}


void MainWindow::on_NextButtonSelected_clicked()
{
    ui->stackedWidget->setCurrentIndex(2);
}


void MainWindow::on_pushButton_17_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}


void MainWindow::on_pushButton_clicked()
{
    ui->stackedWidget->setCurrentIndex(4);
    tampilkanNota();
}


void MainWindow::on_pushButton_18_clicked()
{
    ui->stackedWidget->setCurrentIndex(2);
}


void MainWindow::on_pushButton_16_clicked()
{
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(
        this,
        "Konfirmasi Pembayaran",
        "Apakah Anda yakin ingin melanjutkan pembayaran?",
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::No)
    {
        return; // batal bayar
    }

    ui->stackedWidget->setCurrentIndex(3);

    tampilkanNota();
}




void MainWindow::on_pushButton_2_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
    resetPesananMenu();
}


void MainWindow::on_pushButton_21_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);

    resetPesananMenu();
}


void MainWindow::on_pushButton_20_clicked()
{
    ui->stackedWidget->setCurrentIndex(6);
}

void MainWindow::on_comboBox_activated(int index)
{

}

void MainWindow::resetPesananMenu()
{
    for (int i = 0; i < pesanan.size(); ++i) {
            pesanan[i].jumlah = 0;
    }

    countMenu1 = 0;
    countMenu2 = 0;
    countMenu3 = 0;
    countMenu4 = 0;

    ui->lcdMenu1->display(0);
    ui->lcdMenu2->display(0);
    ui->lcdMenu3->display(0);
    ui->lcdMenu4->display(0);

    ui->nameLine->clear();
    ui->nominalLine->clear();
    ui->textNota->clear();

    ui->comboBox->setCurrentIndex(0);
    ui->comboBox_2->setCurrentIndex(0);

}


void MainWindow::on_page4_customContextMenuRequested(const QPoint &pos)
{

}

