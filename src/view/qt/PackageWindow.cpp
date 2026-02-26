#include "PackageWindow.h"
#include <QInputDialog>
#include <QFileDialog>
#include <QMessageBox>
#include <QDialog>
#include <QFormLayout>
#include <QLineEdit>
#include <QSpinBox>
#include <QCheckBox>
#include <QPlainTextEdit>
#include <QHeaderView>
#include <QCloseEvent>
#include <memory>
#include "../model/entities/Package.h"
#include "../model/entities/EmptyPackage.h"
#include "PackageEditDialog.h"

PackageWindow::PackageWindow(QWidget *parent)
    : QMainWindow(parent)
{
    central = new QWidget(this);
    layout = new QVBoxLayout(central);


    table = new QTableWidget(0, 5, this);
    table->setHorizontalHeaderLabels({"Type", "Name", "Version", "Last Version", "Installed"});

    resize(900, 600);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    table->setSizeAdjustPolicy(QAbstractScrollArea::AdjustToContents);



    btnInfo = new QPushButton("Info");
    btnAdd = new QPushButton("Add Package");
    btnInstall = new QPushButton("Install");
    btnUninstall = new QPushButton("Uninstall");
    btnRemove = new QPushButton("Remove Package");
    btnLoad = new QPushButton("Load");
    btnSave = new QPushButton("Save");
    btnEdit = new QPushButton("Edit");
    btnUpdateAll = new QPushButton("Update System");
    btnCleanUnused = new QPushButton("Clean Unused Packages");
    

    layout->addWidget(table);
    layout->addWidget(btnInfo);
    layout->addWidget(btnAdd);
    layout->addWidget(btnRemove);
    layout->addWidget(btnEdit);
    layout->addWidget(btnInstall);
    layout->addWidget(btnUninstall);
    layout->addWidget(btnUpdateAll);
    layout->addWidget(btnCleanUnused);
    layout->addWidget(btnLoad);
    layout->addWidget(btnSave);
    layout->setStretchFactor(table, 1);
    setCentralWidget(central);

    connect(btnEdit, &QPushButton::clicked, this, &PackageWindow::onEditClicked);
    connect(btnAdd, &QPushButton::clicked, this, &PackageWindow::onAddClicked);
    connect(btnInfo, &QPushButton::clicked, this, &PackageWindow::onInfoClicked);
    connect(btnInstall, &QPushButton::clicked, this, &PackageWindow::onInstallClicked);
    connect(btnUninstall, &QPushButton::clicked, this, &PackageWindow::onUninstallClicked);
    connect(btnRemove, &QPushButton::clicked, this, &PackageWindow::onRemoveClicked);
    connect(btnLoad, &QPushButton::clicked, this, &PackageWindow::onLoadClicked);
    connect(btnSave, &QPushButton::clicked, this, &PackageWindow::onSaveClicked);
    connect(btnUpdateAll, &QPushButton::clicked, this, &PackageWindow::onUpdateAllClicked);
    connect(btnCleanUnused, &QPushButton::clicked, this, &PackageWindow::onCleanUnusedClicked);

    refreshTable();
}

void PackageWindow::onUpdateAllClicked() {
    auto updates = controller.updateSystem();
    
    if (updates.empty()) {
        QMessageBox::information(this, "Update System", "No packages were updated.");
        return;
    }

    QString msg = "Updated packages:\n\n";

    for (const auto& u : updates)
        msg += QString::fromStdString(u) + "\n";

    QMessageBox::information(this, "Update System", msg);

    refreshTable();
}

void PackageWindow::onCleanUnusedClicked() {
    controller.cleanAux();

    QMessageBox::information(this, "Clean Unused Packages", "Done");

    refreshTable();
}

void PackageWindow::refreshTable() {
    auto list = controller.getAll();
    table->setRowCount(list.size());
    int row = 0;

    for (auto& p : list) {
        table->setItem(row, 0,
            new QTableWidgetItem(QString::fromStdString(
                p->getType() == PackageType::MAIN ? "MAIN" :
                p->getType() == PackageType::AUXILIARY ? "AUX" :
                "EMPTY"
            ))
        );

        table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(p->getName())));
        table->setItem(row, 2, new QTableWidgetItem(QString::number(p->getVersion())));

        size_t last = 0;
        if (auto real = std::dynamic_pointer_cast<Package>(p))
            last = real->getLastVersion();

        table->setItem(row, 3, new QTableWidgetItem(QString::number(last)));

        table->setItem(row, 4, new QTableWidgetItem(p->isInstalled() ? "Yes" : "No"));
        for (int c = 0; c < table->columnCount(); c++) {
            table->item(row, c)->setTextAlignment(Qt::AlignCenter);
        }
        row++;

    }
}

void PackageWindow::onEditClicked() {
    int row = table->currentRow();
    if (row < 0) return;

    QString name = table->item(row, 1)->text();
    auto pkg = controller.getInfo(name.toStdString());
    if (!pkg) return;

    PackageEditDialog dlg(this, pkg->getType(), pkg);
    if (dlg.exec() != QDialog::Accepted)
        return;

    if (pkg->getType() == PackageType::EMPTY)
        controller.removePackage(pkg->getName());
    else{
        controller.uninstall(pkg->getName());
        controller.removePackage(pkg->getName(), pkg->getVersion());
    }

    if (dlg.resultType == PackageType::EMPTY)
        controller.addPackage(std::make_shared<EmptyPackage>(dlg.linkedName));
    else
        controller.addPackage(std::make_shared<Package>(
            dlg.resultType,
            dlg.name,
            dlg.publisher,
            dlg.lastVersion,
            dlg.currentVersion,
            dlg.dependencies,
            std::vector<std::shared_ptr<IPackageBase>>{},
            dlg.installed
        ));

    refreshTable();
}


void PackageWindow::onInfoClicked() {
    int row = table->currentRow();
    if (row < 0) return;

    QString name = table->item(row, 1)->text();  
    auto pkg = controller.getInfo(name.toStdString());

    if (!pkg) {
        QMessageBox::warning(this, "Error", "Package not found!");
        return;
    }

    QString info;

    info += "Type: ";
    if (pkg->getType() == PackageType::MAIN) info += "MAIN\n";
    else if (pkg->getType() == PackageType::AUXILIARY) info += "AUXILIARY\n";
    else info += "EMPTY\n";

    info += "Name: " + QString::fromStdString(pkg->getName()) + "\n";
    info += "Installed: " + QString(pkg->isInstalled() ? "Yes\n" : "No\n");

    if (auto real = std::dynamic_pointer_cast<Package>(pkg)) {
        info += "Publisher: " + QString::fromStdString(real->getPublisher()) + "\n";
        info += "Version: " + QString::number(real->getVersion()) + "\n";
        info += "Last Version: " + QString::number(real->getLastVersion()) + "\n";
        info += "Required packages:\n";

        for (auto &req : real->getRequiredPackageNames())
            info += "  - " + QString::fromStdString(req) + "\n";
    }

    if (auto e = std::dynamic_pointer_cast<EmptyPackage>(pkg)) {
        info += "Linked package: " + QString::fromStdString(e->getLinkedPackageName()) + "\n";
    }

    QMessageBox::information(this, "Package Info", info);
}


void PackageWindow::onAddClicked() {
    QStringList types = { "MAIN", "AUXILIARY", "EMPTY" };
    bool ok = false;

    QString chosen = QInputDialog::getItem(
        this, "Package Type", "Select:", types, 0, false, &ok);

    if (!ok) return;

    PackageType type =
        (chosen == "MAIN") ? PackageType::MAIN :
        (chosen == "AUXILIARY") ? PackageType::AUXILIARY :
                                  PackageType::EMPTY;

    PackageEditDialog dlg(this, type);
    if (dlg.exec() != QDialog::Accepted)
        return;

    try {
        if (type == PackageType::EMPTY) {
            controller.addPackage(std::make_shared<EmptyPackage>(dlg.linkedName));
        } else {
            controller.addPackage(std::make_shared<Package>(
                type,
                dlg.name,
                dlg.publisher,
                dlg.lastVersion,
                dlg.currentVersion,
                dlg.dependencies,
                std::vector<std::shared_ptr<IPackageBase>>{},
                dlg.installed
            ));
        }
    } catch(std::exception &e) {
        QMessageBox::critical(this, "Error", e.what());
    }

    refreshTable();
}


void PackageWindow::onInstallClicked() {
    int row = table->currentRow();
    if (row < 0) return;

    QString name = table->item(row, 1)->text();

    try {
        controller.install(name.toStdString());
    } catch (const std::exception &e) {
        QMessageBox::critical(this, "Error", QString::fromStdString(e.what()));
    }
    refreshTable();
}

void PackageWindow::onUninstallClicked() {
    int row = table->currentRow();
    if (row < 0) return;

    QString name = table->item(row, 1)->text();

    try {
        controller.uninstall(name.toStdString());
    } catch (const std::exception &e) {
        QMessageBox::critical(this, "Error", QString::fromStdString(e.what()));
    }
    refreshTable();
}

void PackageWindow::onRemoveClicked() {
    int row = table->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "Remove", "Select a package row first.");
        return;
    }

    QString name = table->item(row, 1)->text();
    QString versionStr = table->item(row, 2)->text();
    bool ok;
    size_t version = static_cast<size_t>(versionStr.toUInt(&ok));
    if (!ok) {
        QMessageBox::critical(this, "Error", "Invalid version in table.");
        return;
    }

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Confirm remove",
        QString("Remove package %1 v%2 ?").arg(name).arg(versionStr),
        QMessageBox::Yes | QMessageBox::No);
    if (reply != QMessageBox::Yes) return;

    try {
        controller.removePackage(name.toStdString(), version);
    } catch (const std::exception &e) {
        QMessageBox::critical(this, "Error", QString::fromStdString(e.what()));
    }
    refreshTable();
}

void PackageWindow::onLoadClicked() {
    QString file = QFileDialog::getOpenFileName(this, "Load Packages", "", "Text Files (*.txt);;All Files (*)");
    if (file.isEmpty()) return;

    try {
        controller.load(file.toStdString());
    } catch (const std::exception &e) {
        QMessageBox::critical(this, "Error loading", QString::fromStdString(e.what()));
    }
    refreshTable();
}

void PackageWindow::onSaveClicked() {
    QString file = QFileDialog::getSaveFileName(this, "Save Packages", "", "Text Files (*.txt);;All Files (*)");
    if (file.isEmpty()) return;

    try {
        controller.save(file.toStdString());
    } catch (const std::exception &e) {
        QMessageBox::critical(this, "Error saving", QString::fromStdString(e.what()));
    }
}
