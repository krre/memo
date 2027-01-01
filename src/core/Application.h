#pragma once
#include "src/config.h"
#include <QApplication>
#include <QMessageBox>

class Application : public QApplication {
public:
    static constexpr auto Organization = "Memo";
    static constexpr auto Name = "Memo";
    static constexpr auto Version = PROJECT_VERSION;
    inline static const auto Url = QStringLiteral("https://github.com/krre/memo");
    inline static const auto ReleasesUrl = Url + QStringLiteral("/releases");
    static constexpr auto Years = "2019-2027";
    static constexpr auto BuildDate = __DATE__;
    static constexpr auto BuildTime = __TIME__;

    Application(int& argc, char* argv[]);

    static QMessageBox::StandardButton critical(const QString& text, QWidget* parent);
    static QMessageBox::StandardButton information(const QString& text, QWidget* parent);
    static QMessageBox::StandardButton question(const QString& text, QWidget* parent);
    static QMessageBox::StandardButton warning(const QString& text, QWidget* parent);

    static QMessageBox::StandardButton deleteTaskQuestion(QWidget* parent);

private:
    void installTranslators();
};
