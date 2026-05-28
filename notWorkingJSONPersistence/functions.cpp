bool NotesModel::loadFromDisk() {
    QFile storageFile {storagePath()};
    if (!storageFile.exists()) {
        qDebug() << "File doesn't exist yet";
        return false;
    }

    qDebug() << "LOAD PATH:" << storagePath();
    qDebug() << "LOAD SIZE:" << QFileInfo(storagePath()).size();
    qDebug() << "LOAD MODIFIED:" << QFileInfo(storagePath()).lastModified();
    if (!storageFile.open(QIODevice::ReadOnly)) {
        qDebug() << "Failed to open file";
        return false;
    }

    qDebug() << "LOAD PATH:" << storagePath();
    QByteArray cleaned {storageFile.readAll()};
    qDebug() << "Raw (actually cleaned) JSON: " << cleaned;
    qDebug() << "RAW SIZE:" << storageFile.size();
    qDebug() << "RAW CONTENT:" << cleaned;
    storageFile.seek(0);
    QJsonParseError err;
    const QJsonDocument doc {QJsonDocument::fromJson(cleaned, &err)};
    if (err.error != QJsonParseError::NoError) {
        qDebug() << "JSON PARSE ERROR: " << err.errorString();
        return false;
    }

    if (!doc.isArray()) {
        qDebug() << "JSON is not an array";
        return false;
    }

    beginResetModel();

    qDebug() << "doc.isArray:" << doc.isArray();
    qDebug() << "doc.isObject:" << doc.isObject();
    qDebug() << "doc.isNull:" << doc.isNull();

    const QJsonArray arr {doc.array()};
    qDebug() << "Array size:" << arr.size();
    for (const QJsonValue& value : arr) {
        qDebug() << "Loop entered";
        qDebug() << "Type: " << value.type();
        if (!value.isObject()) {
            continue;
        }
        const QJsonObject obj = value.toObject();

        Note note {};
        QJsonValue titleValue {obj.value("title")};
        note.title = titleValue.isString() ? titleValue.toString() : "<Unrecognized>";

        QJsonValue contentValue {obj.value("content")};
        note.content = contentValue.isString() ? contentValue.toString() : "<unrecognized>";

        QJsonValue timestampValue {obj.value("timestamp")};
        if (timestampValue.isString()) {
            note.timestamp = QDateTime::fromString(timestampValue.toString(), Qt::ISODate);
        }
        if (!note.timestamp.isValid()) {
            note.timestamp = QDateTime::currentDateTime();
        }
        qDebug() << "before push";
        m_notes.push_back(std::move(note));
    }
    endResetModel();
    emit countChanged();
    return true;
}


QString NotesModel::storagePath() const {
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/danil_notes.json";
}


bool NotesModel::saveToDisk() const {
    const QString path {storagePath()};

    if (!QDir().mkpath(QFileInfo(path).absolutePath())) {
        return false;
    }

    QJsonArray notesArr {};
    for (const Note& note : m_notes) {
        QJsonObject obj {};
        obj["title"] = note.title;
        obj["content"] = note.content;
        obj["timestamp"] = note.timestamp.toString(Qt::ISODate);
        notesArr.append(obj);
    }

    QSaveFile save {storagePath()};
    qDebug() << "SAVE PATH:" << storagePath();
    if (!save.open(QIODevice::WriteOnly)) {
        return false;
    }

    if (save.write(QJsonDocument(notesArr).toJson(QJsonDocument::Compact)) == -1) {
        return false;
    }

    bool ok = save.commit();

    qDebug() << "SAVE RESULT:" << ok;
    qDebug() << "SAVE PATH:" << storagePath();
    qDebug() << "SAVE SIZE:" << QFileInfo(storagePath()).size();
    qDebug() << "SAVE MODIFIED:" << QFileInfo(storagePath()).lastModified();

    return ok;
}