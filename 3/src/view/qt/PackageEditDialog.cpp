#include "PackageEditDialog.h"

PackageEditDialog::PackageEditDialog(
        QWidget *parent,
        PackageType t,
        std::shared_ptr<IPackageBase> existing)
    : QDialog(parent), type(t), pkg(existing)
{
    resultType = t;

    setWindowTitle(existing ? "Edit Package" : "Create Package");

    QFormLayout *form = new QFormLayout(this);

    if (type == PackageType::EMPTY)
        buildEmptyUI(form);
    else
        buildNormalUI(form);

    // ok/cancel
    QDialogButtonBox *btn = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel
    );
    connect(btn, &QDialogButtonBox::accepted, this, &PackageEditDialog::onAccept);
    connect(btn, &QDialogButtonBox::rejected, this, &PackageEditDialog::reject);

    form->addRow(btn);
}

void PackageEditDialog::buildEmptyUI(QFormLayout *form)
{
    linkedEdit = new QLineEdit(this);
    form->addRow("Linked package:", linkedEdit);

    if (pkg)
    {
        auto e = std::dynamic_pointer_cast<EmptyPackage>(pkg);
        if (e)
            linkedEdit->setText(QString::fromStdString(e->getLinkedPackageName()));
    }
}

void PackageEditDialog::buildNormalUI(QFormLayout *form)
{
    nameEdit = new QLineEdit(this);
    publisherEdit = new QLineEdit(this);
    currentVersionSpin = new QSpinBox(this);
    lastVersionSpin = new QSpinBox(this);
    installedCheck = new QCheckBox(this);
    depsEdit = new QPlainTextEdit(this);

    currentVersionSpin->setRange(0, 1'000'000);
    lastVersionSpin->setRange(0, 1'000'000);

    depsEdit->setPlaceholderText("One dependency per line");

    form->addRow("Name:", nameEdit);
    form->addRow("Publisher:", publisherEdit);
    form->addRow("Current version:", currentVersionSpin);
    form->addRow("Last version:", lastVersionSpin);
    form->addRow("Installed:", installedCheck);
    form->addRow("Dependencies:", depsEdit);

    if (pkg)
    {
        auto p = std::dynamic_pointer_cast<Package>(pkg);
        if (p)
        {
            nameEdit->setText(QString::fromStdString(p->getName()));
            publisherEdit->setText(QString::fromStdString(p->getPublisher()));
            currentVersionSpin->setValue(p->getVersion());
            lastVersionSpin->setValue(p->getLastVersion());
            installedCheck->setChecked(p->isInstalled());

            for (auto &d : p->getRequiredPackageNames())
                depsEdit->appendPlainText(QString::fromStdString(d));
        }
    }
}

void PackageEditDialog::onAccept()
{
    if (type == PackageType::EMPTY)
    {
        linkedName = linkedEdit->text().trimmed().toStdString();
    }
    else
    {
        name = nameEdit->text().trimmed().toStdString();
        publisher = publisherEdit->text().trimmed().toStdString();

        currentVersion = static_cast<size_t>(currentVersionSpin->value());
        lastVersion = static_cast<size_t>(lastVersionSpin->value());
        installed = installedCheck->isChecked();

        dependencies.clear();

        QStringList list = depsEdit->toPlainText().split("\n", Qt::SkipEmptyParts);
        for (auto &s : list)
            dependencies.push_back(s.trimmed().toStdString());
    }

    accept();
}

void PackageEditDialog::closeEvent(QCloseEvent *event)
{
    // ensure any active input method is hidden and focus cleared before the surface is destroyed
    QWidget *fw = this->focusWidget();
    if (fw) fw->clearFocus();

    if (QGuiApplication::inputMethod())
        QGuiApplication::inputMethod()->hide();

    // behave exactly like pressing Cancel
    reject();
    event->accept();
}