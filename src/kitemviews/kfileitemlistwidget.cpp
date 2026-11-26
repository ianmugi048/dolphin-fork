/*
 * SPDX-FileCopyrightText: 2011 Peter Penz <peter.penz19@gmail.com>
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "kfileitemlistwidget.h"
#include "kfileitemlistview.h"
#include "kfileitemmodel.h"
#include "kitemlistview.h"

#include "dolphin_contentdisplaysettings.h"

#include <KFormat>
#include <KLocalizedString>

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QMimeDatabase>
#include <QColor>
#include <QFileInfo>
#include <QMimeType>

KFileItemListWidgetInformant::KFileItemListWidgetInformant()
    : KStandardItemListWidgetInformant()
{
}

KFileItemListWidgetInformant::~KFileItemListWidgetInformant() = default;

QString KFileItemListWidgetInformant::itemText(int index, const KItemListView *view) const
{
    Q_ASSERT(qobject_cast<KFileItemModel *>(view->model()));
    KFileItemModel *fileItemModel = static_cast<KFileItemModel *>(view->model());

    const KFileItem item = fileItemModel->fileItem(index);
    return item.text();
}

bool KFileItemListWidgetInformant::itemIsLink(int index, const KItemListView *view) const
{
    Q_ASSERT(qobject_cast<KFileItemModel *>(view->model()));
    KFileItemModel *fileItemModel = static_cast<KFileItemModel *>(view->model());

    const KFileItem item = fileItemModel->fileItem(index);
    return item.isLink();
}

QString KFileItemListWidgetInformant::roleText(const QByteArray &role, const QHash<QByteArray, QVariant> &values, ForUsageAs forUsageAs) const
{
    QString text;
    const QVariant roleValue = values.value(role);
    QLocale local;
    KFormat formatter(local);

    // Implementation note: In case if more roles require a custom handling
    // use a hash + switch for a linear runtime.

    auto formatDate = [formatter, local, forUsageAs](const QDateTime &time) {
        if (ContentDisplaySettings::useShortRelativeDates()) {
            return formatter.formatRelativeDateTime(time,
                                                    forUsageAs == KStandardItemListWidgetInformant::ForUsageAs::DisplayedText ? QLocale::ShortFormat
                                                                                                                              : QLocale::LongFormat);
        } else {
            return local.toString(time, forUsageAs == KStandardItemListWidgetInformant::ForUsageAs::DisplayedText ? QLocale::ShortFormat : QLocale::LongFormat);
        }
    };

    if (role == "size") {
        if (values.value("isDir").toBool()) {
            if (!roleValue.isNull() && roleValue != -1) {
                // The item represents a directory.
                if (ContentDisplaySettings::directorySizeMode() == ContentDisplaySettings::EnumDirectorySizeMode::ContentCount
                    || roleValue == -2 /* size is invalid */) {
                    //  Show the number of sub directories instead of the file size of the directory.
                    const int count = values.value("count").toInt();
                    text = i18ncp("@item:intable", "%1 item", "%1 items", count);
                } else {
                    // if we have directory size available
                    const KIO::filesize_t size = roleValue.value<KIO::filesize_t>();
                    text = formatter.formatByteSize(size);
                }
            }
        } else {
            const KIO::filesize_t size = roleValue.value<KIO::filesize_t>();
            text = formatter.formatByteSize(size);
        }
    } else if (role == "modificationtime" || role == "creationtime" || role == "accesstime") {
        bool ok;
        const long long time = roleValue.toLongLong(&ok);
        if (ok && time != -1) {
            const QDateTime dateTime = QDateTime::fromSecsSinceEpoch(time);
            text = formatDate(dateTime);
        }
    } else if (role == "deletiontime" || role == "imageDateTime") {
        const QDateTime dateTime = roleValue.toDateTime();
        if (dateTime.isValid()) {
            text = formatDate(dateTime);
        }
    } else if (role == "dimensions") {
        const auto dimensions = roleValue.toSize();
        if (dimensions.isValid()) {
            text = i18nc("width × height", "%1 × %2", dimensions.width(), dimensions.height());
        }
    } else if (role == "permissions") {
        const auto permissions = roleValue.value<QVariantList>();

        switch (ContentDisplaySettings::usePermissionsFormat()) {
        case ContentDisplaySettings::EnumUsePermissionsFormat::SymbolicFormat:
            text = permissions.at(0).toString();
            break;
        case ContentDisplaySettings::EnumUsePermissionsFormat::NumericFormat:
            text = QString::number(permissions.at(1).toInt(), 8);
            break;
        case ContentDisplaySettings::EnumUsePermissionsFormat::CombinedFormat:
            text = QLatin1String("%1 (%2)").arg(permissions.at(0).toString()).arg(permissions.at(1).toInt(), 0, 8);
            break;
        }
    } else {
        text = KStandardItemListWidgetInformant::roleText(role, values, forUsageAs);
    }

    return text;
}

QFont KFileItemListWidgetInformant::customizedFontForLinks(const QFont &baseFont) const
{
    // The customized font should be italic if the file is a symbolic link.
    QFont font(baseFont);
    font.setItalic(true);
    return font;
}

KFileItemListWidget::KFileItemListWidget(KItemListWidgetInformant *informant, QGraphicsItem *parent)
    : KStandardItemListWidget(informant, parent)
{
}

KFileItemListWidget::~KFileItemListWidget() = default;

KItemListWidgetInformant *KFileItemListWidget::createInformant()
{
    return new KFileItemListWidgetInformant();
}

bool KFileItemListWidget::isRoleRightAligned(const QByteArray &role) const
{
    return role == "size" || role == "permissions";
}

bool KFileItemListWidget::isHidden() const
{
    return data().value("isHidden").toBool();
}

QFont KFileItemListWidget::customizedFont(const QFont &baseFont) const
{
    // The customized font should be italic if the file is a symbolic link.
    QFont font(baseFont);
    font.setItalic(data().value("isLink").toBool());
    return font;
}

QPair<QColor, QColor> KFileItemListWidget::mimeCategoryColors() const
{
    const QHash<QByteArray, QVariant> values = data();

    const QPair<QColor, QColor> directory{QColor("#B58A42"), QColor("#FFE08A")};
    const QPair<QColor, QColor> script{QColor("#8F70B8"), QColor("#D9B8FF")};
    const QPair<QColor, QColor> executable{QColor("#B83D3D"), QColor("#FF7A7A")};
    const QPair<QColor, QColor> archive{QColor("#B97848"), QColor("#FFB98A")};
    const QPair<QColor, QColor> document{QColor("#438D9A"), QColor("#8FEBFF")};
    const QPair<QColor, QColor> image{QColor("#B76580"), QColor("#FFA8C6")};
    const QPair<QColor, QColor> config{QColor("#7A8FA6"), QColor("#9CC4F0")};
    const QPair<QColor, QColor> backup{QColor("#8A8F98"), QColor("#C3C9D4")};
    const QPair<QColor, QColor> audio{QColor("#5FA37A"), QColor("#7DEFA6")};
    const QPair<QColor, QColor> video{QColor("#B0568F"), QColor("#FF7AC8")};
    const QPair<QColor, QColor> code{QColor("#6FA0C8"), QColor("#7CCBFF")};
    const QPair<QColor, QColor> text{QColor("#B8A98A"), QColor("#F2E3BC")};
    const QPair<QColor, QColor> binaryData{QColor("#8F8FD0"), QColor("#B4B4FF")};

    if (values.value("isDir").toBool()) {
        return directory;
    }

    // Extension overrides take precedence over MIME classification.
    static const QHash<QString, QPair<QColor, QColor>> extensionOverrides = {
        {QStringLiteral("py"), script},
        {QStringLiteral("sh"), script},
        {QStringLiteral("md"), document},
        {QStringLiteral("bak"), backup},
        {QStringLiteral("orig"), backup},
        {QStringLiteral("old"), backup},
        {QStringLiteral("tmp"), backup},
        {QStringLiteral("swp"), backup},
        {QStringLiteral("rej"), backup},
        {QStringLiteral("conf"), config},
        {QStringLiteral("cfg"), config},
        {QStringLiteral("ini"), config},
        {QStringLiteral("toml"), config},
        {QStringLiteral("yaml"), config},
        {QStringLiteral("yml"), config},
        {QStringLiteral("json"), config},
        {QStringLiteral("xml"), config},
        {QStringLiteral("desktop"), config},
        {QStringLiteral("service"), config},
        {QStringLiteral("c"), code},
        {QStringLiteral("h"), code},
        {QStringLiteral("cpp"), code},
        {QStringLiteral("rs"), code},
        {QStringLiteral("go"), code},
        {QStringLiteral("js"), code},
        {QStringLiteral("ts"), code},
        {QStringLiteral("java"), code},
        {QStringLiteral("kt"), code},
        {QStringLiteral("css"), code},
        {QStringLiteral("html"), code},
        {QStringLiteral("php"), code},
        {QStringLiteral("txt"), text},
        {QStringLiteral("log"), text},
        {QStringLiteral("csv"), text},
        {QStringLiteral("tsv"), text},
        {QStringLiteral("iso"), archive},
        {QStringLiteral("img"), archive},
        {QStringLiteral("deb"), archive},
        {QStringLiteral("rpm"), archive},
        {QStringLiteral("apk"), archive},
        {QStringLiteral("jar"), archive},
    };

    const QString suffix = QFileInfo(values.value("text").toString()).suffix().toLower();
    const auto override = extensionOverrides.constFind(suffix);
    if (override != extensionOverrides.constEnd()) {
        return override.value();
    }

    const QString mimeName = values.value("mimeType").toString();
    if (mimeName.isEmpty()) {
        return {};
    }

    const QMimeType mime = QMimeDatabase().mimeTypeForName(mimeName);
    if (!mime.isValid()) {
        return {};
    }

    const auto inheritsAny = [&mime](std::initializer_list<const char *> names) {
        for (const char *name : names) {
            if (mime.inherits(QLatin1String(name))) {
                return true;
            }
        }
        return false;
    };

    if (mimeName.startsWith(QLatin1String("image/"))) {
        return image;
    }
    if (mimeName.startsWith(QLatin1String("audio/"))) {
        return audio;
    }
    if (mimeName.startsWith(QLatin1String("video/"))) {
        return video;
    }
    if (inheritsAny({"application/x-executable", "application/x-pie-executable", "application/vnd.appimage"})) {
        return executable;
    }
    if (inheritsAny({"text/x-script", "application/x-shellscript", "text/x-python", "application/x-perl", "application/x-ruby"})) {
        return script;
    }
    if (inheritsAny({"application/zip", "application/x-tar", "application/gzip", "application/zstd", "application/x-xz",
                     "application/x-bzip2", "application/x-7z-compressed", "application/vnd.rar"})) {
        return archive;
    }
    if (inheritsAny({"application/pdf", "application/msword", "application/epub+zip", "text/markdown",
                     "application/vnd.oasis.opendocument.text",
                     "application/vnd.openxmlformats-officedocument.wordprocessingml.document"})) {
        return document;
    }
    if (mimeName == QLatin1String("application/x-zerosize")
        || mimeName == QLatin1String("inode/x-empty")
        || mime.inherits(QLatin1String("text/plain"))) {
        return text;
    }
    if (mimeName == QLatin1String("application/octet-stream")) {
        return binaryData;
    }

    return {};
}

int KFileItemListWidget::selectionLength(const QString &text) const
{
    // If item is a directory, use the whole text length for
    // selection (ignore all points)
    if (data().value("isDir").toBool()) {
        return numberOfUnicodeCharactersIn(text);
    }

    int indexOfExtension = text.length();

    QMimeDatabase db;
    const QString extension = db.suffixForFileName(text);
    if (extension.isEmpty()) {
        // For an unknown extension just exclude the extension after
        // the last dot. This does not work for multiple extensions like
        // *.tar.gz but usually this is anyhow a known extension.
        indexOfExtension = text.lastIndexOf(QLatin1Char('.'));

        // if there either is no dot, or the last dot is the first or last char, treat as no extension.
        if (indexOfExtension < 1 || indexOfExtension == text.length() - 1) {
            indexOfExtension = text.length();
        }
    } else {
        indexOfExtension -= extension.length() + 1;
    }

    return numberOfUnicodeCharactersIn(text.left(indexOfExtension));
}

void KFileItemListWidget::hoverSequenceStarted()
{
    KFileItemListView *view = listView();

    if (!view) {
        return;
    }

    const QUrl itemUrl = data().value("url").toUrl();

    view->setHoverSequenceState(itemUrl, 0);
}

void KFileItemListWidget::forceUpdate()
{
    updateAdditionalInfoTextColor();
    // icon layout does not include the icons in the item selection rectangle
    // so its icon does not need updating
    if (listView()->itemLayout() != KStandardItemListView::ItemLayout::IconsLayout) {
        invalidateIconCache();
    }
    update();
}

void KFileItemListWidget::hoverSequenceIndexChanged(int sequenceIndex)
{
    KFileItemListView *view = listView();

    if (!view || !data().value("supportsSequencing").toBool()) {
        return;
    }

    const QUrl itemUrl = data().value("url").toUrl();

    view->setHoverSequenceState(itemUrl, sequenceIndex);

    // Force-update the displayed icon
    invalidateIconCache();
    update();
}

void KFileItemListWidget::hoverSequenceEnded()
{
    KFileItemListView *view = listView();

    if (!view) {
        return;
    }

    view->setHoverSequenceState(QUrl(), 0);
}

KFileItemListView *KFileItemListWidget::listView()
{
    return dynamic_cast<KFileItemListView *>(parentItem());
}

#include "moc_kfileitemlistwidget.cpp"
