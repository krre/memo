#include "TestSettings.h"

void TestSettings::setValue(const QString &key, const QVariant &value) {
    m_settings[key] = value;
}

QVariant TestSettings::value(const QString &key, const QVariant &defaultValue) const {
    return m_settings.contains(key) ? m_settings[key] : defaultValue;
}

void TestSettings::setList(const QString &key, const QVariantList &list) {
    m_settings[key] = list;
}

QVariantList TestSettings::list(const QString &key) const {
    return m_settings[key].toList();
}
