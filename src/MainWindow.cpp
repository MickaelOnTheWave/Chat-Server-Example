#include "MainWindow.h"
#include "./ui_MainWindow.h"


bool NetworkServer::Start(const std::string& address, const unsigned int port)
{
   return true;
}

bool NetworkServer::Stop()
{
   return true;
}

void NetworkServer::SetHandlers(ConnectionHandler _connectHandler, ConnectionHandler _disconnectHandler, ReceivedDataHandler _receivedHandler)
{
   connectHandler = _connectHandler;
   disconnectHandler = _disconnectHandler;
   dataReceivedHandler = _receivedHandler;
}

/********/

MainWindow::MainWindow(QWidget *parent)
   : QMainWindow(parent)
   , ui(new Ui::MainWindow)
{
   ui->setupUi(this);

   server = std::make_unique<NetworkServer>();

   auto connectHandler = [this](const std::string& client)
   {
      OnClientConnected(client.c_str());
   };
   auto disconnectHandler = [this](const std::string& client)
   {
      OnClientDisconnected(client.c_str());
   };
   auto dataReceivedHandler = [this](const std::string& client, const std::vector<uint8_t>& buffer)
   {
      QByteArray qBuffer;
      qBuffer.resize(buffer.size());
      for (int i=0; i<buffer.size(); ++i)
         qBuffer.append(buffer[i]);
      OnClientDataReceived(client.c_str(), qBuffer);
   };
   server->SetHandlers(connectHandler, disconnectHandler, dataReceivedHandler);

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
   Log(QString("Received from %1 : [%2]").arg(clientAddress, data.toHex(' ').constData()));
}

void MainWindow::Log(const QString& message)
{
   ui->logEdit->append(message);
}

QString MainWindow::GetConnectionDescription() const
{
   return ui->ipEdit->text() + ":" + QString::number(ui->portBox->value());
}
