#include "PasswordGenerator.h"
#include <QLineEdit>
#include <QSpinBox>
#include <QPushButton>
#include <QCheckBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QRandomGenerator>
#include <QGuiApplication>
#include <QClipboard>

PasswordGenerator::PasswordGenerator(Settings* settings) : StandardWindow(settings) {
    setWindowTitle(tr("Password Generator"));

    m_passwordLineEdit = new QLineEdit;
    m_passwordLineEdit->setReadOnly(true);

    auto copyButton = new QPushButton(tr("Copy"));
    connect(copyButton, &QPushButton::clicked, this, [this] { QGuiApplication::clipboard()->setText(m_passwordLineEdit->text()); });

    auto passwordLayout = new QHBoxLayout;
    passwordLayout->addWidget(m_passwordLineEdit);
    passwordLayout->addWidget(copyButton);

    m_lengthSpinBox = new QSpinBox;
    m_lengthSpinBox->setRange(5, 20);
    m_lengthSpinBox->setValue(12);

    m_symbolsCheckBox = new QCheckBox(tr("Special symbols"));

    auto generateButton = new QPushButton(tr("Generate"));
    connect(generateButton, &QPushButton::clicked, this, &PasswordGenerator::generate);

    auto optionsLayout = new QHBoxLayout;
    optionsLayout->addWidget(m_lengthSpinBox);
    optionsLayout->addWidget(m_symbolsCheckBox);
    optionsLayout->addStretch();

    auto formLayout = new QFormLayout;
    formLayout->addRow(tr("Password:"), passwordLayout);
    formLayout->addRow(tr("Length:"), optionsLayout);
    formLayout->addRow(generateButton);
    formLayout->itemAt(formLayout->indexOf(generateButton))->setAlignment(Qt::AlignCenter);

    setLayout(formLayout);
    generate();
}

QString PasswordGenerator::settingsGroup() const {
    return "PasswordGenerator";
}

QSize PasswordGenerator::initialSize() const {
    return QSize(300, sizeHint().height());
}

void PasswordGenerator::generate() {
    // First symbol always letter
    QString password = generateLetter();
    auto generator = QRandomGenerator::system();
    const int symbolTypeCount = 2 + (m_symbolsCheckBox->isChecked() ? 1 : 0);

    for (int i = 0; i < m_lengthSpinBox->value() - 1; ++i) {
        const int type = generator->bounded(symbolTypeCount);

        switch (type) {
            case 0:
                password += generateLetter();
                break;
            case 1:
                password += generateDigit();
                break;
            case 2:
                password += generateSpecialSymbol();
                break;
            default:
                break;
        }
    }

    m_passwordLineEdit->setText(password);
}

QChar PasswordGenerator::generateLetter() const {
    const int n = QRandomGenerator::system()->bounded(52);
    return QChar(n < 26 ? 'A' + n : 'a' + (n - 26));
}

QChar PasswordGenerator::generateDigit() const {
    return QChar('0' + QRandomGenerator::system()->bounded(10));
}

QChar PasswordGenerator::generateSpecialSymbol() const {
    const QString specials = "!@#$%^&*()-_=+[]{}?";
    return specials.at(QRandomGenerator::system()->bounded(specials.size()));
}
