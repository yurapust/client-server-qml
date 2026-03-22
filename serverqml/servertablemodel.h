#ifndef SERVERTABLEMODEL_H
#define SERVERTABLEMODEL_H

#include <QObject>
#include <QAbstractTableModel>
#include <qqml.h>

class ServerTableModel : public QAbstractTableModel
{
    Q_OBJECT
    QML_ELEMENT
public:
    explicit ServerTableModel(QObject *parent = nullptr);
    int rowCount(const QModelIndex & = QModelIndex()) const override;
    int columnCount(const QModelIndex & = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    // list - список названий для столбцов
    Q_INVOKABLE
    void setHeader(const QStringList &list);
    // list - список значений строки
    Q_INVOKABLE
    void addRow(const QStringList &list);
    // list - список значений строки
    Q_INVOKABLE
    void addOrChangeRow(const QStringList &list);

private:
    QList<QString> header;
    QList<QList<QString>> table;
};

#endif // SERVERTABLEMODEL_H
