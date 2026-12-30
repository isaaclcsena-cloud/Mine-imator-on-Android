#pragma once
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QStandardPaths>

// Copia os dados do APK para uma pasta gravável na 1ª execução
inline QString InstallAndroidData()
{
	const QString dest = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/";
	if (QFile::exists(dest + ".installed"))
		return dest;

	bool ok = true;
	for (const QString dir : { "Data", "Particles", "Schematics" })
	{
		QDirIterator it("assets:/" + dir, QDir::Files, QDirIterator::Subdirectories);
		while (it.hasNext())
		{
			const QString from = it.next();
			const QString to = dest + from.mid(QString("assets:/").size());
			QDir().mkpath(QFileInfo(to).path());
			QFile::remove(to);
			ok = QFile::copy(from, to) && ok;
			QFile::setPermissions(to, QFile::ReadOwner | QFile::WriteOwner);
		}
	}
	if (ok)
		QFile(dest + ".installed").open(QIODevice::WriteOnly);
	return dest;
}
