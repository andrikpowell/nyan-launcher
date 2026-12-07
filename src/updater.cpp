#include "updater.h"
#include <mainwindow.h>

static bool updateAvailable(QString current, QString latest)
{
    QRegularExpression versionPattern("(\\d+(?:\\.\\d+)*)");
    QRegularExpressionMatch currentMatch = versionPattern.match(current);
    QRegularExpressionMatch latestMatch = versionPattern.match(latest);

    if (!currentMatch.hasMatch() || !latestMatch.hasMatch()) return false;

    QVersionNumber currentVersion = QVersionNumber::fromString(currentMatch.captured(1));
    QVersionNumber latestVersion = QVersionNumber::fromString(latestMatch.captured(1));
    return QVersionNumber::compare(currentVersion, latestVersion) < 0;
}

QString getLatestLauncherVersion()
{
    QString portversion = getGameVersion();

    QNetworkRequest request((QUrl(LAUNCHER_API)));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    #if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
      request.setAttribute(QNetworkRequest::FollowRedirectsAttribute, true);
    #endif
    request.setTransferTimeout(10000);
    QNetworkAccessManager nam;
    QNetworkReply *reply = nam.get(request);
    while (!reply->isFinished())
    {
        qApp->processEvents();
    }

    QJsonObject jsonobj = QJsonDocument::fromJson(reply->readAll()).object();
    foreach (const QString &key, jsonobj.keys())
    {
        QJsonValue value = jsonobj.value(key);
        if (key == "name")
        {
            return value.toString();
        }
    }

    reply->deleteLater();
    return "";
}

bool updateLauncherDialog(bool manualReq)
{

    QString current = version;
    QString latest = getLatestLauncherVersion();

    QMessageBox msgBox;
    msgBox.setText("Nyan Launcher " + current);
    msgBox.setWindowTitle("Update");
    msgBox.adjustSize();

    if (latest == "" && manualReq)
    {
        msgBox.setInformativeText("Failed to get information about the latest Nyan Launcher version. Try again later.");
        msgBox.addButton("Close", QMessageBox::NoRole);
        msgBox.exec();
    }
    else if (updateAvailable(current, latest))
    {
        msgBox.setInformativeText("Available: " + latest +
                                  "\n\n"
                                  "This will open the website where you can download the latest version.");

        QPushButton *buttonYes = msgBox.addButton("Update", QMessageBox::YesRole);
        msgBox.addButton("Close", QMessageBox::NoRole);
        msgBox.setDefaultButton(buttonYes);
        msgBox.exec();
        if (msgBox.clickedButton() == buttonYes)
        {
            updateLauncher();
            return true;
        }
    }
    else if (manualReq)
    {
        msgBox.setInformativeText("Up to Date");
        msgBox.addButton("Close", QMessageBox::NoRole);
        msgBox.exec();
    }
    return false;
}

void updateLauncher() { QDesktopServices::openUrl(QUrl(LAUNCHER_REPO + "/releases/latest")); }

QString getGameVersion()
{
    QString path = getGamePath();

    if (QFile(path).exists())
    {
        QProcess process;
        process.setWorkingDirectory(QStandardPaths::writableLocation(QStandardPaths::HomeLocation));
        process.start(path, {"-v"});
        process.waitForFinished();

        QList<QByteArray> output = process.readAll().split(' ');

        if (output.size() >= 2) return output[1];
        else return "";
    }
    else return "";
}

QString getLatestGameVersion()
{
    QString portversion = getGameVersion();

    QNetworkRequest request((QUrl(GAME_API)));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    #if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
      request.setAttribute(QNetworkRequest::FollowRedirectsAttribute, true);
    #endif
    request.setTransferTimeout(10000);
    QNetworkAccessManager nam;
    QNetworkReply *reply = nam.get(request);
    while (!reply->isFinished())
    {
        qApp->processEvents();
    }

    QJsonObject jsonobj = QJsonDocument::fromJson(reply->readAll()).object();
    foreach (const QString &key, jsonobj.keys())
    {
        QJsonValue value = jsonobj.value(key);
        if (key == "name")
        {
            return value.toString();
        }
    }

    reply->deleteLater();
    return "";
}

bool updateGameDialog(bool manualReq)
{
    QString current = getGameVersion();
    QString latest = getLatestGameVersion();

    QMessageBox msgBox;
    msgBox.setText("Nyan Doom " + current);
    msgBox.setWindowTitle("Update");
    msgBox.adjustSize();

    if (current == "")
    {
#if defined(Q_OS_WIN)
        msgBox.setInformativeText("It seems you do not have Nyan Doom installed.\n"
                                  "Make sure that the Launcher and Nyan Doom are in the same folder  OR  click 'Install'"
                                  "\n\n"
                                  "This will download and extract the latest version to the current folder.\n"
                                  "A CMD window will appear to perform this action.");
        QPushButton *buttonYes = msgBox.addButton("Install", QMessageBox::YesRole);
#elif defined(Q_OS_MACOS)
        msgBox.setInformativeText("It seems you do not have Nyan Doom installed.\n"
                                  "Click 'Install'"
                                  "\n\n"
                                  "This will download and install the latest version, inside the Launcher's App Bundle.\n"
                                  "A Terminal window will appear to perform this action.");
        QPushButton *buttonYes = msgBox.addButton("Install", QMessageBox::YesRole);
#elif defined(Q_OS_LINUX)
        msgBox.setInformativeText("It seems you do not have Nyan Doom installed.\n"
                                  "Install Nyan Doom using your prefered package manager  OR  Download the official AppImage and put it in your $PATH");
        QPushButton *buttonYes = msgBox.addButton("Go to Downloads", QMessageBox::YesRole);
#endif
        msgBox.addButton("Close", QMessageBox::NoRole);
        msgBox.setDefaultButton(buttonYes);
        msgBox.exec();
        if (msgBox.clickedButton() == buttonYes)
        {
            updateGame();
            return true;
        }
    }
    else if (latest == "" && manualReq)
    {
        msgBox.setInformativeText("Failed to get information about the latest Nyan Doom version. Try again later.");
        msgBox.addButton("Close", QMessageBox::NoRole);
        msgBox.exec();
    }
    else if (updateAvailable(current, latest))
    {
#if defined(Q_OS_WIN)
        msgBox.setInformativeText("Available: " + latest +
                                  "\n\n"
                                  "This will download and extract the latest version to the current folder.\n"
                                  "A CMD window will appear to perform this action.");
        QPushButton *buttonYes = msgBox.addButton("Update", QMessageBox::YesRole);
#elif defined(Q_OS_MACOS)
        msgBox.setInformativeText("Available: " + latest +
                                  "\n\n"
                                  "This will download and install the latest version, inside the Launcher's App Bundle.\n"
                                  "A Terminal window will appear to perform this action.");
        QPushButton *buttonYes = msgBox.addButton("Update", QMessageBox::YesRole);
#elif defined(Q_OS_LINUX)
        msgBox.setInformativeText("Available: " + latest +
                                  "\n\n"
                                  "You can get the latest version by using your prefered package manager  OR  Downloading the official AppImage and putting it in your $PATH");
        QPushButton *buttonYes = msgBox.addButton("Go to Downloads", QMessageBox::YesRole);
#endif
        msgBox.addButton("Close", QMessageBox::NoRole);
        msgBox.setDefaultButton(buttonYes);
        msgBox.exec();
        if (msgBox.clickedButton() == buttonYes)
        {
            updateGame();
            return true;
        }
    }
    else if (manualReq)
    {
        msgBox.setInformativeText("Up to Date");
        msgBox.addButton("Close", QMessageBox::NoRole);
        msgBox.exec();
    }
    return false;
}

void updateGame()
{
    // clang-format off
#if defined(Q_OS_MAC)
    QProcess process;
    process.startDetached("sh", {"-c", "rm /tmp/nyan-updater-macos.sh;"
                                       "curl -L -o /tmp/nyan-updater-macos.sh " + GAME_UPDATER_MACOS + ";"
                                       "p2=" + launcherfolder + "/../Resources;"
                                       "p2=${p2//\\//\\\\/};"
                                       "sed -i -e s/'$1'/$p2/g /tmp/nyan-updater-macos.sh;"
                                       "chmod +x /tmp/nyan-updater-macos.sh;"
                                       "open -na Terminal --args /tmp/nyan-updater-macos.sh"});
#elif defined(Q_OS_WIN)
    QProcess process;
    process.setCreateProcessArgumentsModifier([] (QProcess::CreateProcessArguments *args)
                                              {
                                                  args->flags |= CREATE_NEW_CONSOLE;
                                                  args->startupInfo->dwFlags &= ~STARTF_USESTDHANDLES;
                                                  args->startupInfo->dwFlags |= STARTF_USEFILLATTRIBUTE;
                                              });
    process.setProgram("cmd.exe");
    process.setArguments({"/c", "powershell -command New-Item \"%temp%\\nyan-doom-temp\" -type directory -force && "
                                "powershell -command (Invoke-WebRequest -OutFile '%temp%\\nyan-doom-temp\\nyan-updater-windows.bat' -Uri " + GAME_UPDATER_WINDOWS + ") && " +
                                "powershell -command Start-Process -FilePath '%temp%\\nyan-doom-temp\\nyan-updater-windows.bat' -WorkingDirectory '" + launcherfolder + "' -ArgumentList . -Wait -NoNewWindow && exit"});
    process.startDetached();
#elif defined(Q_OS_LINUX)
    QDesktopServices::openUrl(QUrl(GAME_REPO + "/releases/latest"));
#endif
    // clang-format on
}
