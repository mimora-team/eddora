#pragma once

#include <QAbstractListModel>
#include <QVariantList>
#include <QVariantMap>
#include <QVector>

// Incremental model for the virtualized preview. Updating the model in place
// lets the ListView keep its existing delegates instead of resetting the whole
// block list on every edit.
class PreviewModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum Role {
        BlockRole = Qt::UserRole + 1,
    };

    explicit PreviewModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE void updateBlocks(const QVariantList &blocks);
    Q_INVOKABLE QVariantList applyHeadingCollapse(const QVariantList &blocks,
                                                  const QVariantMap &collapsed) const;

private:
    QVector<QVariantMap> m_blocks;
};
