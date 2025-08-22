#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->cbTo->addItem("postgres");
    ui->cbTo->addItem("oracle");

    ui->cbFrom->addItem("postgres");
    ui->cbFrom->addItem("oracle");
    ui->cbFrom->setCurrentIndex(1);

    connect(ui->cbTo, SIGNAL(currentIndexChanged(int)), this, SLOT(changeCbTo(int)));
    connect(ui->cbFrom, SIGNAL(currentIndexChanged(int)), this, SLOT(changeCbFrom(int)));
    connect(ui->btnRevers, SIGNAL(clicked(bool)), this, SLOT(reversLanguage(bool)));
    connect(ui->btnStartTranslate, SIGNAL(clicked(bool)), this, SLOT(startTranclate(bool)));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::reversLanguage(bool)
{
    int tmp = ui->cbTo->currentIndex();
    ui->cbTo->setCurrentIndex(ui->cbFrom->currentIndex());
    ui->cbFrom->setCurrentIndex(tmp);
}

void MainWindow::startTranclate(bool)
{
    translateSQL::DictionaryType typeDict;

    if(ui->cbFrom->currentText() == "postgres")
        if(ui->cbTo->currentText() == "oracle")
            typeDict = translateSQL::DictionaryType::postgresToOracle;

    if(ui->cbFrom->currentText() == "oracle")
        if(ui->cbTo->currentText() == "postgres")
            typeDict = translateSQL::DictionaryType::oracleToPostgres;

    QStringList textListFrom = getTextFromTextEdit(ui->teFrom);
    QStringList textListTo;
    for( const auto &i : textListFrom)
    {
        QString tmp = i.toUpper();
        textListTo.push_back(translater.translateString(tmp, typeDict));
    }
    QString textTo = textListTo.join('\n');
    ui->teTo->setText(textTo);
}

void MainWindow::changeCbTo(int)
{

}

void MainWindow::changeCbFrom(int)
{

}

QStringList MainWindow::getTextFromTextEdit(const QTextEdit *te)
{
    QString str = te->toPlainText();
    QStringList strList = str.split('\n');
    return strList;
}
