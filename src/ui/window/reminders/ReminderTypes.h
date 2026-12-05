#pragma once
#include <QObject>

enum class Mode {
    Once,
    Repeat
};

inline QString modeToString(Mode mode) {
    switch (mode) {
        case Mode::Once:   return QObject::tr("Once");
        case Mode::Repeat: return QObject::tr("Repeat");
    }

    return {};
}
