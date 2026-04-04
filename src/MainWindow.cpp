#include "MainWindow.h"
#include "./ui_MainWindow.h"

MainWindow::MainWindow(QWidget *parent)
   : QMainWindow(parent)
   , ui(new Ui::MainWindow)
{
   ui->setupUi(this);

   connect(ui->startStopButton, &QPushButton::clicked, this, &MainWindow::OnStartStopConnection);
   connect(ui->clearLogButton, &QPushButton::clicked, this, &MainWindow::OnClearLogs);
}

MainWindow::~MainWindow()
{
   delete ui;
}

void MainWindow::OnStartStopConnection()
{
   if (serverStarted)
   {
      Log("Stopping server");
      ui->startStopButton->setText("Start");
   }
   else
   {
      Log("Starting server");
      ui->startStopButton->setText("Stop");
   }
   serverStarted = !serverStarted;
}

void MainWindow::OnClearLogs()
{
   ui->logEdit->clear();
}

void MainWindow::Log(const QString& message)
{
   ui->logEdit->append(message);
}
