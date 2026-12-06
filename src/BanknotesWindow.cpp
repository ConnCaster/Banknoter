#include "BanknotesWindow.h"
#include "ui_BanknotesWindow.h"

#include <QApplication>
#include <QTableWidget>
#include <QMessageBox>
#include <QLayout>
#include <QScreen>
#include <QScrollBar>

#include <algorithm>

BanknotesWindow::BanknotesWindow(QWidget *parent)
    : QMainWindow(parent),
    ui_(std::make_unique<Ui::BanknotesWindow>()) {
    if (const auto* activeWindow = QApplication::activeWindow()) {
        setScreen(activeWindow->screen());
    }

    ui_->setupUi(this);

    auto* header = ui_->banknotesTable->horizontalHeader();
    header->setSectionResizeMode(QHeaderView::Interactive);

    auto* table = ui_->banknotesTable;
    try {
        db_manager_ = std::make_unique<database::DatabaseManager>(std::string(database::db_path));
        auto banknotes = db_manager_->GetAllRows<database::Banknote>();

        table->clearContents();
        table->setColumnCount(9);
        table->setHorizontalHeaderLabels({
            tr("Валюта"), tr("Номинал"), tr("Страна"), tr("Год"),
            tr("Количество"), tr("Состояние"), tr("Материал"),
            tr("Описание"), tr("Цена покупки")
        });
        table->setRowCount(static_cast<int>(banknotes.size()));

        for (int row = 0; row < table->rowCount(); ++row) {
            const auto& b = banknotes[static_cast<std::size_t>(row)];

            table->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(b.name)));
            table->setItem(row, 1, new QTableWidgetItem(QString::number(b.nominal)));
            table->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(b.country)));
            table->setItem(row, 3, new QTableWidgetItem(QString::number(b.year)));
            table->setItem(row, 4, new QTableWidgetItem(QString::number(b.amount)));
            table->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(b.condition)));
            table->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(b.material)));
            table->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(b.description)));
            table->setItem(row, 8, new QTableWidgetItem(QString::number(b.purchase_prise)));
        }

        table->resizeColumnsToContents();

        constexpr int maxColumnWidths[] = {150, 110, 230, 80, 130, 120, 120, 320, 150};
        for (int column = 0; column < table->columnCount(); ++column) {
            const int minimumWidth = header->sectionSizeHint(column);
            const int maximumWidth = std::max(minimumWidth, maxColumnWidths[column]);
            table->setColumnWidth(column, std::clamp(table->columnWidth(column), minimumWidth, maximumWidth));
        }

        table->setSizeAdjustPolicy(QAbstractScrollArea::AdjustToContents);
        table->doItemsLayout();
        layout()->activate();

        const int requiredWidth = sizeHint().width() + table->verticalScrollBar()->sizeHint().width();
        int targetWidth = requiredWidth;
        if (const auto* currentScreen = screen()) {
            targetWidth = std::min(targetWidth, currentScreen->availableGeometry().width() - 40);
        }

        int deficit = requiredWidth - targetWidth;
        int shrinkableWidth = 0;
        for (int column = 0; column < table->columnCount(); ++column) {
            shrinkableWidth += std::max(0, table->columnWidth(column) - header->sectionSizeHint(column));
        }
        for (int column = 0; column < table->columnCount() && deficit > 0 && shrinkableWidth > 0; ++column) {
            const int capacity = std::max(0, table->columnWidth(column) - header->sectionSizeHint(column));
            const int reduction = std::min(capacity, static_cast<int>((static_cast<qint64>(deficit) * capacity + shrinkableWidth - 1) / shrinkableWidth));
            if (reduction > 0) {
                table->setColumnWidth(column, table->columnWidth(column) - reduction);
            }
            deficit -= reduction;
            shrinkableWidth -= capacity;
        }
        resize(targetWidth, height());
    } catch (const std::exception& ex) {
        table->setRowCount(0);
        QMessageBox::critical(this, tr("Ошибка базы данных"), QString::fromUtf8(ex.what()));
    }

    connect(ui_->exitButton, &QPushButton::clicked, this, [this] () {
      this->close();
    });

    connect(ui_->backButton, &QPushButton::clicked, this, &BanknotesWindow::BackRequested);
}

BanknotesWindow::~BanknotesWindow() = default;