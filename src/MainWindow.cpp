#include "MainWindow.h"
#include "./ui_MainWindow.h"

#include "PosixTcpServer.h"

MainWindow::MainWindow(QWidget *parent)
   : QMainWindow(parent)
   , ui(new Ui::MainWindow)
{
   ui->setupUi(this);

   server = std::make_unique<PosixTcpServer>();

   auto connectHandler = [this](const std::string& client)
   {
      QMetaObject::invokeMethod(this, "OnClientConnected", Qt::QueuedConnection, Q_ARG(const QString&, client.c_str()));
   };
   auto disconnectHandler = [this](const std::string& client)
   {
      QMetaObject::invokeMethod(this, "OnClientDisconnected", Qt::QueuedConnection, Q_ARG(const QString&, client.c_str()));
   };
   auto dataReceivedHandler = [this](const std::string& client, const std::vector<uint8_t>& buffer)
   {
      QByteArray qBuffer;
      qBuffer.resize(buffer.size());
      for (int i=0; i<buffer.size(); ++i)
         qBuffer[i] = buffer[i];
      qBuffer.append('\0');

      QMetaObject::invokeMethod(this, "OnClientDataReceived", Qt::QueuedConnection,
                                 Q_ARG(const QString&, client.c_str()),
                                 Q_ARG(const QByteArray&, qBuffer));
   };
   server->SetHandlers(connectHandler, disconnectHandler, dataReceivedHandler);
   server->SetWaitTime(std::chrono::milliseconds(10));

   connect(ui->startStopButton, &QPushButton::clicked, this, &MainWindow::OnStartStopConnection);
   connect(ui->clearLogButton, &QPushButton::clicked, this, &MainWindow::OnClearLogs);
   connect(ui->clientDisconnectButton, &QPushButton::clicked, this, &MainWindow::OnDisconnectClient);
   connect(ui->clientDisconnectAllButton, &QPushButton::clicked, this, &MainWindow::OnDisconnectAllClients);
   connect(ui->sendButton, &QPushButton::clicked, this, &MainWindow::OnSend);
   connect(ui->sendAllButton, &QPushButton::clicked, this, &MainWindow::OnSendToAll);
}

MainWindow::~MainWindow()
{
   server->Stop();
   delete ui;
}

void MainWindow::OnStartStopConnection()
{
   if (serverStarted)
   {
      Log("Stopping server");
      ui->startStopButton->setText("Start");
      const bool ok = server->Stop();
      if (ok)
      {
         ui->startStopButton->setText("Start");
         Log("Server stopped successfully.");
         serverStarted = false;
      }
      else
         Log("Server stop error : ");
   }
   else
   {
      Log("Starting server ...");
      const bool ok = server->Start(ui->ipEdit->text().toStdString(), ui->portBox->value());
      if (ok)
      {
         ui->startStopButton->setText("Stop");
         Log("Server started successfully. Now listening at " + GetConnectionDescription());
         serverStarted = true;
      }
      else
         Log("Server start error : ");
   }
}

void MainWindow::OnClearLogs()
{
   ui->logEdit->clear();
}

void MainWindow::OnDisconnectClient()
{
}

void MainWindow::OnDisconnectAllClients()
{
}

void MainWindow::OnSend()
{

}

void MainWindow::OnSendToAll()
{

}

void MainWindow::OnClientConnected(const QString& clientAddress)
{
   Log("Connection received from " + clientAddress);
}

void MainWindow::OnClientDisconnected(const QString& clientAddress)
{
   Log(clientAddress + " disconnected");
}

void MainWindow::OnClientDataReceived(const QString& clientAddress, const QByteArray& data)
{
   if (ui->rawDataBox->isChecked())
      Log(QString("Received from %1 : [%2]").arg(clientAddress, data.toHex(' ').constData()));

   const QString prettyMessage(data);
   Log(QString("%1 : %2").arg(clientAddress, prettyMessage));
}

void MainWindow::Log(const QString& message)
{
   ui->logEdit->append(message);
}

QString MainWindow::GetConnectionDescription() const
{
   return ui->ipEdit->text() + ":" + QString::number(ui->portBox->value());
}
