#pragma once
#include "StandardWindow.h"

class QLineEdit;
class QSpinBox;
class QCheckBox;

class PasswordGenerator : public StandardWindow {
    Q_OBJECT
public:
    PasswordGenerator(Settings* settings);

protected:
    QString settingsGroup() const override;
    QSize initialSize() const override;

private slots:
    void generate();

private:
    QChar generateLetter() const;
    QChar generateDigit() const;
    QChar generateSpecialSymbol() const;

    QLineEdit* m_passwordLineEdit = nullptr;
    QSpinBox* m_lengthSpinBox = nullptr;
    QCheckBox* m_symbolsCheckBox = nullptr;
};
