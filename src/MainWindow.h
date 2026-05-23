#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "AbstractServer.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
   Q_OBJECT

public:
   MainWindow(QWidget *parent = nullptr);
   ~MainWindow();

private slots:
   void OnStartStopConnection();
   void OnClearLogs();
   void OnDisconnectClient();
   void OnDisconnectAllClients();
   void OnSend();
   void OnSendToAll();

   void OnClientConnected(const QString& clientAddress);
   void OnClientDisconnected(const QString& clientAddress);
   void OnClientDataReceived(const QString& clientAddress, const QByteArray& data);

private:
   void Log(const QString& message);
   QString GetConnectionDescription() const;

   int FindRowInClientView(const QString& label);
   DataFrame CreateDataBuffer(const QString& message) const;

   Ui::MainWindow *ui;
   bool serverStarted = false;
   std::unique_ptr<AbstractServer> server;
};
#endif // MAINWINDOW_H
