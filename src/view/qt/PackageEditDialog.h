#pragma once
#include <QDialog>
#include <QFormLayout>
#include <QLineEdit>
#include <QSpinBox>
#include <QCheckBox>
#include <QPlainTextEdit>
#include <QDialogButtonBox>
#include <memory>
#include "../model/entities/Package.h"
#include "../model/entities/EmptyPackage.h"

class PackageEditDialog : public QDialog {
    Q_OBJECT
public:
    PackageEditDialog(
        QWidget *parent,
        PackageType type,
        std::shared_ptr<IPackageBase> existing = nullptr
    );

    PackageType resultType;
    std::string name;
    std::string publisher;
    size_t currentVersion;
    size_t lastVersion;
    bool installed;
    std::vector<std::string> dependencies;

    std::string linkedName;

private:
    PackageType type;
    std::shared_ptr<IPackageBase> pkg;

    QLineEdit *nameEdit = nullptr;
    QLineEdit *publisherEdit = nullptr;
    QSpinBox *currentVersionSpin = nullptr;
    QSpinBox *lastVersionSpin = nullptr;
    QCheckBox *installedCheck = nullptr;
    QPlainTextEdit *depsEdit = nullptr;

    QLineEdit *linkedEdit = nullptr;

    void buildEmptyUI(QFormLayout *form);
    void buildNormalUI(QFormLayout *form);

private slots:
    void onAccept();

protected:
    void closeEvent(QCloseEvent *event) override;

};
