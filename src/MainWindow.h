#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class NetworkServer
{
public:
   using ConnectionHandler = std::function<void(const std::string&)>;
   using ReceivedDataHandler = std::function<void(const std::string&, std::vector<uint8_t>)>;

   bool Start(const std::string& address, const unsigned int port);
   bool Stop();

   void SetHandlers(ConnectionHandler _connectHandler, ConnectionHandler _disconnectHandler,
                    ReceivedDataHandler _receivedHandler);

private:
   ConnectionHandler connectHandler;
   ConnectionHandler disconnectHandler;
   ReceivedDataHandler dataReceivedHandler;
};

class MainWindow : public QMainWindow
{
   Q_OBJECT

public:
   MainWindow(QWidget *parent = nullptr);
   ~MainWindow();

private slots:
   void OnStartStopConnection();
   void OnClearLogs();
   void OnClientConnected(const QString& clientAddress);
   void OnClientDisconnected(const QString& clientAddress);
   void OnClientDataReceived(const QString& clientAddress, const QByteArray& data);

private:
   void Log(const QString& message);
   QString GetConnectionDescription() const;

   Ui::MainWindow *ui;
   bool serverStarted = false;
   std::unique_ptr<NetworkServer> server;
};
#endif // MAINWINDOW_H
