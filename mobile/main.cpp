#include "connect.h"
#include "brandinfo.h"
#include "design.h"
#include "language.h"
#include "phone.h"
#include <QApplication>
#include <QBuffer>
#include <QImage>
#include <QSslSocket>
#include <QSurfaceFormat>
#include <QSysInfo>

// The viewer for phones and tablets. One window to connect, then the session.
int main(int argc,char **argv) {
#ifdef Q_OS_ANDROID
    // Every window draws with OpenGL from the start. Otherwise Qt makes the
    // window of a session anew when the first video picture arrives.
    qputenv("QT_WIDGETS_RHI","1");qputenv("QT_WIDGETS_RHI_BACKEND","opengl");
#endif
    // Video is drawn with OpenGL ES 3. Phones without it draw with the processor.
    QSurfaceFormat format;
#ifdef Q_OS_MACOS
    format.setVersion(3,2);format.setProfile(QSurfaceFormat::CoreProfile);
#else
    format.setVersion(3,0);
#endif
    QSurfaceFormat::setDefaultFormat(format);
    QApplication app(argc,argv);
    const QString product=QString::fromUtf8(nova::brand::name);
    QCoreApplication::setOrganizationName(QString::fromUtf8(nova::brand::organization));
    QCoreApplication::setApplicationName(product);
    QCoreApplication::setApplicationVersion(NOVA_VERSION);
    if (app.arguments().contains("--check-runtime")) {
        // No invitation, network or saved settings.
        QImage sample(64,64,QImage::Format_RGB32);sample.fill(Qt::darkCyan);
        for (const auto *format:{"PNG","JPEG"}) {
            QByteArray data;QBuffer buffer(&data);
            if (buffer.open(QIODevice::WriteOnly) && sample.save(&buffer,format) && QImage::fromData(data,format).size()==sample.size()) continue;
            qCritical().noquote()<<product<<"needs Qt PNG and JPEG support.";
            return 3;
        }
        qInfo().noquote()<<product<<"mobile viewer"<<app.applicationVersion()<<QSysInfo::buildCpuArchitecture()
                         <<"Qt"<<qVersion()<<app.platformName()<<"TLS"<<QSslSocket::activeBackend();
        return 0;
    }
    // The home screen hides during a session, and comes back after it.
    app.setQuitOnLastWindowClosed(false);
    nova::Phone::start();
    nova::Language::start();
    nova::styleApp();
    int result;
    do {
        nova::Connect window;
#if defined(Q_OS_ANDROID) || defined(Q_OS_IOS)
        window.showMaximized();
#else
        window.resize(412,860);window.show();
#endif
        result=app.exec();
        if (result!=nova::Language::changed) break;
        nova::Language::start();
        // The style depends on the script.
        if (nova::ui::followsSystem()) nova::ui::followSystem();
        else nova::ui::setDarkMode(nova::ui::darkMode());
    } while (true);
    return result;
}
