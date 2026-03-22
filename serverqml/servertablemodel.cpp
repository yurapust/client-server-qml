#include "servertablemodel.h"
#include <QDebug>
#include <algorithm>
#include <utility>

ServerTableModel::ServerTableModel(QObject *parent) : QAbstractTableModel(parent) {}

int ServerTableModel::rowCount(const QModelIndex &) const
{
    return table.size();
}

int ServerTableModel::columnCount(const QModelIndex &) const
{
    return header.size();
}

QVariant ServerTableModel::data(const QModelIndex &index, int role) const
{
    switch (role) {
    case Qt::DisplayRole:
    {
        return  table.at(index.row()).at(index.column());
    }
    default:
        break;
    }

    return QVariant();
}

QVariant ServerTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole) {
        return QVariant();
    }
    if (orientation == Qt::Horizontal && section < header.size()) {
        return header[section];
    }

    if(orientation == Qt::Vertical){
        return QVariant::fromValue(section + 1) ;
    }
    return QVariant();
}

QHash<int, QByteArray> ServerTableModel::roleNames() const
{
    return { {Qt::DisplayRole, "display"} };
}

// list - список названий для столбцов
void ServerTableModel::setHeader(const QStringList &list)
{
    beginInsertColumns(index(0, 0), 0, list.size());
    for (int i = 0; i < list.size(); ++i) {
        header.append(list[i]);
    }
    endInsertColumns();
}

// list - список значений строки
void ServerTableModel::addRow(const QStringList &list)
{
    auto rowNum = table.size();
    QList<QString> row;
    beginInsertRows(index(rowNum, 0), rowNum, rowNum + 1);
    for (int i = 0; i < list.size(); ++i) {
        row.append(list[i]);
    }
    table.append( std::move(row) );
    endInsertRows();
}

// list - список значений строки
void ServerTableModel::addOrChangeRow(const QStringList &list)
{
    auto result = std::find_if(table.begin(), table.end(), [&list](const auto &row) {return row[0] == list[0];});

    if (result != table.end()) { // Client exists in the table
        auto rowNum = result - table.begin();
        // Status
        (*result)[2] = list[2];
        dataChanged(index(rowNum, 2), index(rowNum, 2));
    }
    else {
        addRow(list);
    }
}


