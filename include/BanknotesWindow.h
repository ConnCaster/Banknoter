#ifndef BANKNOTER_BANKNOTESWINDOW_H
#define BANKNOTER_BANKNOTESWINDOW_H

#include <QMainWindow>
#include <memory>

#include "core/database/db_manager.h"

namespace Ui {
    class BanknotesWindow;
}

class BanknotesWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit BanknotesWindow(QWidget* parent = nullptr);
    ~BanknotesWindow() override;

signals:
    void BackRequested();

private:
    std::unique_ptr<Ui::BanknotesWindow> ui_;
    std::unique_ptr<database::DatabaseManager> db_manager_;
};

#endif //BANKNOTER_BANKNOTESWINDOW_H
