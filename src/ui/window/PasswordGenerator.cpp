#include "PasswordGenerator.h"
#include <QLineEdit>
#include <QSpinBox>
#include <QPushButton>
#include <QCheckBox>
#include <QFormLayout>
#include <QHBoxLayout>

PasswordGenerator::PasswordGenerator(Settings* settings) : StandardWindow(settings) {
    setWindowTitle(tr("Password Generator"));

    m_passwordLineEdit = new QLineEdit;
    m_passwordLineEdit->setReadOnly(true);

    auto copyButton = new QPushButton(tr("Copy"));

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
}

QString PasswordGenerator::settingsGroup() const {
    return "PasswordGenerator";
}

QSize PasswordGenerator::initialSize() const {
    return QSize(300, sizeHint().height());
}

void PasswordGenerator::generate() {

}
