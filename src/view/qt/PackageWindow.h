#ifndef PACKAGEWINDOW_H
#define PACKAGEWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include "../controller/PackageController.h"
#include "PackageEditDialog.h"

class PackageWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit PackageWindow(QWidget *parent = nullptr);

private slots:
    void refreshTable();
    void onAddClicked();
    void onInstallClicked();
    void onUninstallClicked();
    void onLoadClicked();
    void onSaveClicked();
    void onRemoveClicked();
    void onInfoClicked();
    void onEditClicked();
    void onUpdateAllClicked();
    void onCleanUnusedClicked();

private:
    PackageController controller;

    QWidget *central;
    QVBoxLayout *layout;

    QTableWidget *table;

    QPushButton *btnAdd;
    QPushButton *btnInstall;
    QPushButton *btnUninstall;
    QPushButton *btnLoad;
    QPushButton *btnSave;
    QPushButton *btnRemove;
    QPushButton *btnInfo;
    QPushButton *btnEdit;
    QPushButton *btnUpdateAll;
    QPushButton *btnCleanUnused;
};

#endif // PACKAGEWINDOW_H
