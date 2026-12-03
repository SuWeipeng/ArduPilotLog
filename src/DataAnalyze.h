#ifndef DATAANALYZE_H
#define DATAANALYZE_H

#include "APLQmlWidgetHolder.h"
#include <QGuiApplication>
#include <QScreen>

class DataAnalyze : public APLQmlWidgetHolder
{
public:
    DataAnalyze(const QString& title, QAction* action, QWidget *parent = 0)
        :APLQmlWidgetHolder(title, action, parent)
    {
        Q_UNUSED(title);
        Q_UNUSED(action);
        if (QScreen* screen = QGuiApplication::primaryScreen()) {
            const QRect screenGeometry = screen->geometry();
            this->resize(screenGeometry.width() / 2, screenGeometry.height() / 3);
        } else {
            this->resize(800, 480);
        }
        setSource(QUrl::fromUserInput("qrc:/qml/DataAnalyze.qml"));
    }
};

#endif // DATAANALYZE_H
