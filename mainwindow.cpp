#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "maddy/parser.h"
#include <QClipboard>
#include <QMessageBox>
#include <QIcon>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
  ui->setupUi(this);
    this->setWindowIcon(QIcon(":/m.jpg"));
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::on_resultButton_clicked() {
  auto text = ui->mdText->toPlainText();
  ui->resultText->setMarkdown(text);
  std::shared_ptr<maddy::ParserConfig> config =
      std::make_shared<maddy::ParserConfig>();
  std::shared_ptr<maddy::Parser> parser =
      std::make_shared<maddy::Parser>(config);
  std::string sText = text.toStdString();
  std::istringstream input(sText);
  ui->HTMLtext->setPlainText(QString::fromStdString(parser->Parse(input)));
}

void MainWindow::on_copyButton_clicked() {
  QMessageBox msgbox(this);
  QClipboard *clipboard = QGuiApplication::clipboard();
  QString text;
  if (ui->HTMLtext->toPlainText().isEmpty()) {
    text = "Please convert text first before copying!";
  } else {
    clipboard->setText(ui->HTMLtext->toPlainText());
    text = "The HTML text has been successfully copied!";
  }
  msgbox.setText(text);
  msgbox.exec();
}
