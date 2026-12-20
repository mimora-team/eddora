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

QVariantList PreviewModel::applyHeadingCollapse(const QVariantList &blocks,
                                                const QVariantMap &collapsed) const
{
    auto headingLevel = [](const QVariantMap &block) {
        if (block.value(QStringLiteral("type")).toString() != QLatin1String("heading"))
            return 0;
        return qBound(1, block.value(QStringLiteral("level")).toInt(), 6);
    };

    // Annotate every heading with a stable key (level + rendered HTML +
    // occurrence) and the size of its section, then filter hidden blocks.
    QVariantList annotated;
    annotated.reserve(blocks.size());
    QHash<QString, int> occurrences;
    const int count = int(blocks.size());
    for (int i = 0; i < count; ++i) {
        QVariantMap block = blocks.at(i).toMap();
        const int level = headingLevel(block);
        if (level > 0) {
            const QString baseKey = QString::number(level) + QLatin1Char(':')
                                    + block.value(QStringLiteral("html")).toString();
            const int occurrence = occurrences.value(baseKey, 0);
            occurrences.insert(baseKey, occurrence + 1);
            const QString key = baseKey + QLatin1Char(':') + QString::number(occurrence);
            int next = i + 1;
            while (next < count) {
                const int nextLevel = headingLevel(blocks.at(next).toMap());
                if (nextLevel > 0 && nextLevel <= level)
                    break;
                ++next;
            }
            const int hiddenCount = next - i - 1;
            const bool collapsible = hiddenCount > 0;
            block.insert(QStringLiteral("headingKey"), key);
            block.insert(QStringLiteral("collapsible"), collapsible);
            block.insert(QStringLiteral("collapsed"),
                         collapsible && collapsed.value(key, false).toBool());
            block.insert(QStringLiteral("hiddenCount"), hiddenCount);
        }
        annotated.append(block);
    }

    QVariantList visible;
    visible.reserve(annotated.size());
    int collapsedLevel = 0;
    for (const QVariant &entry : annotated) {
        const QVariantMap block = entry.toMap();
        const int level = headingLevel(block);
        if (level > 0) {
            if (collapsedLevel > 0) {
                if (level <= collapsedLevel)
                    collapsedLevel = 0;
                else
                    continue;
            }
            visible.append(block);
            if (block.value(QStringLiteral("collapsed")).toBool())
                collapsedLevel = level;
        } else if (collapsedLevel == 0) {
            visible.append(block);
        }
    }
    return visible;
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
