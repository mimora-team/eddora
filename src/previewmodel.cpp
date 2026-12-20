#include "previewmodel.h"

#include <utility>

namespace {

bool sameContent(const QVariantMap &left, const QVariantMap &right)
{
    if (left.size() != right.size())
        return false;
    static const QString lineKey = QStringLiteral("line");
    for (auto it = left.constBegin(); it != left.constEnd(); ++it) {
        if (it.key() == lineKey)
            continue;
        const auto other = right.constFind(it.key());
        if (other == right.constEnd() || other.value() != it.value())
            return false;
    }
    return true;
}

} // namespace

PreviewModel::PreviewModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int PreviewModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return int(m_blocks.size());
}

QVariant PreviewModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_blocks.size())
        return QVariant();
    if (role == BlockRole)
        return m_blocks.at(index.row());
    return QVariant();
}

QHash<int, QByteArray> PreviewModel::roleNames() const
{
    return { { BlockRole, QByteArrayLiteral("block") } };
}

void PreviewModel::updateBlocks(const QVariantList &blocks)
{
    QVector<QVariantMap> next;
    next.reserve(blocks.size());
    for (const QVariant &value : blocks)
        next.append(value.toMap());

    if (m_blocks.isEmpty()) {
        if (next.isEmpty())
            return;
        beginInsertRows(QModelIndex(), 0, int(next.size() - 1));
        m_blocks = std::move(next);
        endInsertRows();
        return;
    }

    int prefix = 0;
    const int oldCount = int(m_blocks.size());
    const int newCount = int(next.size());
    while (prefix < oldCount && prefix < newCount
           && sameContent(m_blocks.at(prefix), next.at(prefix))) {
        ++prefix;
    }

    int suffix = 0;
    while (suffix < oldCount - prefix && suffix < newCount - prefix
           && sameContent(m_blocks.at(oldCount - 1 - suffix),
                          next.at(newCount - 1 - suffix))) {
        ++suffix;
    }

    const int oldMiddle = oldCount - prefix - suffix;
    const int newMiddle = newCount - prefix - suffix;

    if (oldMiddle == 0 && newMiddle == 0) {
        m_blocks = std::move(next);
        return;
    }

    if (oldMiddle == newMiddle) {
        m_blocks = std::move(next);
        if (newMiddle > 0) {
            emit dataChanged(index(prefix, 0),
                             index(prefix + newMiddle - 1, 0),
                             { BlockRole });
        }
        return;
    }

    if (oldMiddle > 0) {
        beginRemoveRows(QModelIndex(), prefix, prefix + oldMiddle - 1);
        m_blocks.remove(prefix, oldMiddle);
        endRemoveRows();
    }

    if (newMiddle > 0) {
        beginInsertRows(QModelIndex(), prefix, prefix + newMiddle - 1);
        for (int i = 0; i < newMiddle; ++i)
            m_blocks.insert(prefix + i, next.at(prefix + i));
        endInsertRows();
    }

    // Preserve any line-number-only updates in the model data as well.
    m_blocks = std::move(next);
}
