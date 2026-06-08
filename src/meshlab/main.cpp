/****************************************************************************
* MeshLab                                                           o o     *
* A versatile mesh processing toolbox                             o     o   *
*                                                                _   O  _   *
* Copyright(C) 2005                                                \/)\/    *
* Visual Computing Lab                                            /\/|      *
* ISTI - Italian National Research Council                           |      *
*                                                                    \      *
* All rights reserved.                                                      *
*                                                                           *
* This program is free software; you can redistribute it and/or modify      *
* it under the terms of the GNU General Public License as published by      *
* the Free Software Foundation; either version 2 of the License, or         *
* (at your option) any later version.                                       *
*                                                                           *
* This program is distributed in the hope that it will be useful,           *
* but WITHOUT ANY WARRANTY; without even the implied warranty of            *
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the             *
* GNU General Public License (http://www.gnu.org/licenses/gpl.txt)          *
* for more details.                                                         *
*                                                                           *
****************************************************************************/
#include <common/mlapplication.h>
#include <common/GLExtensionsManager.h>
#include <QDebug>
#include <QDir>
#include <QLibraryInfo>
#include <QLocale>
#include <QMessageBox>
#include <QStandardPaths>
#include <QTranslator>
#include "mainwindow.h"
#include <QGLFormat>
#include <QString>
#include <clocale>
#include <memory>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#include <tchar.h>
#endif //_WIN32

void handleCriticalError(const MLException& exc);

static bool shouldLoadChineseTranslation()
{
	const QString requestedLanguage = QString::fromLocal8Bit(qgetenv("MESHLAB_LANG")).trimmed();
	if (!requestedLanguage.isEmpty()) {
		const QString language = requestedLanguage.toLower().replace('-', '_').replace(" ", "");
		if (language == "c" || language == "posix" || language == "en" || language.startsWith("en_") || language == "english")
			return false;
		if (language == "zh" || language.startsWith("zh_") || language == "chinese" || language == "simplifiedchinese")
			return true;
		qWarning() << "Unknown MESHLAB_LANG value" << requestedLanguage << "- falling back to system locale";
		return QLocale::system().name().startsWith("zh", Qt::CaseInsensitive);
	}

#ifdef MESHLAB_DEFAULT_TO_ZH_CN
	return true;
#else
	return QLocale::system().name().startsWith("zh", Qt::CaseInsensitive);
#endif
}

static QStringList meshlabTranslationSearchPaths()
{
	const QString applicationDir = QCoreApplication::applicationDirPath();
	QStringList paths;
	paths << QDir(applicationDir).filePath("translations");
	paths << QDir(applicationDir).filePath("../Resources/translations");
	paths << QDir(applicationDir).filePath("../share/meshlab/translations");
	paths << QDir(applicationDir).filePath("../../share/meshlab/translations");

	const QString appDataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
	if (!appDataPath.isEmpty()) {
		paths << QDir(appDataPath).filePath("translations");
		paths << QDir(appDataPath).filePath("meshlab/translations");
	}

	const QString genericDataPath = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation);
	if (!genericDataPath.isEmpty())
		paths << QDir(genericDataPath).filePath("meshlab/translations");

	paths.removeDuplicates();
	return paths;
}

static bool installTranslator(
	QCoreApplication& app,
	std::vector<std::unique_ptr<QTranslator>>& translators,
	const QString& translationName,
	const QStringList& searchPaths)
{
	for (const QString& path : searchPaths) {
		std::unique_ptr<QTranslator> translator(new QTranslator(&app));
		if (translator->load(translationName, path)) {
			app.installTranslator(translator.get());
			translators.push_back(std::move(translator));
			return true;
		}
	}
	return false;
}

static void installChineseTranslators(
	QCoreApplication& app,
	std::vector<std::unique_ptr<QTranslator>>& translators)
{
	if (!shouldLoadChineseTranslation())
		return;

	const QString qtTranslationsPath = QLibraryInfo::location(QLibraryInfo::TranslationsPath);
	if (!qtTranslationsPath.isEmpty())
		installTranslator(app, translators, "qtbase_zh_CN", QStringList(qtTranslationsPath));

	installTranslator(app, translators, "meshlab_zh_CN", meshlabTranslationSearchPaths());
}

int main(int argc, char *argv[])
{
	//first thing: if help or version params, then print and close.
	//nothing else needs to be done
	if (argc > 1){
		const QString helpOpt1 = "-h";
		const QString helpOpt2 = "--help";
		const QString versOpt1 = "-v";
		const QString versOpt2 = "--version";
		if(helpOpt1==argv[1] || helpOpt2==argv[1]) {
			std::cout << "Usage:\n"
				  << "  meshlab [<camera_view>] [<meshes>] [<projects>]\n"
				  << "See https://www.meshlab.net for a longer documentation.\n";
			return 0;
		}
		if (versOpt1==argv[1] || versOpt2==argv[1]){
			std::cout << "MeshLab " << meshlab::meshlabCompleteVersion() << "\n";
			return 0;
		}
	}

	MeshLabApplication app(argc, argv);
	std::setlocale(LC_ALL, "C");
	QLocale::setDefault(QLocale::C);
	QCoreApplication::setOrganizationName(MeshLabApplication::organization());
#if QT_VERSION >= 0x050100
	// Enable support for highres images (added in Qt 5.1, but off by default)
	QCoreApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
#endif

	QString tmp = MeshLabApplication::appArchitecturalName(MeshLabApplication::HW_ARCHITECTURE(QSysInfo::WordSize));
	QCoreApplication::setApplicationName(MeshLabApplication::appArchitecturalName(MeshLabApplication::HW_ARCHITECTURE(QSysInfo::WordSize)));
	std::vector<std::unique_ptr<QTranslator>> translators;
	installChineseTranslators(app, translators);

	QGLFormat fmt = QGLFormat::defaultFormat();
	fmt.setAlphaBufferSize(8);
	QGLFormat::setDefaultFormat(fmt);

	GLExtensionsManager::init();
	std::unique_ptr<MainWindow> window;
	try {
		window = std::unique_ptr<MainWindow>(new MainWindow());
	}
	catch (const MLException& exc) {
		handleCriticalError(exc);
		return -1;
	}

	// The Meshlab window dimensions. The default is to start maximized.
	int width = window->mwsettings.startupWindowWidth;
	int height = window->mwsettings.startupWindowHeight;
	if (width > 0 && height > 0) {
		window->resize(width, height);
		window->show();
	} else {
		window->showMaximized();
	}
	
	// This event filter is installed to intercept the open events sent directly by the Operative System.
	FileOpenEater *filterObj=new FileOpenEater(window.get());
	app.installEventFilter(filterObj);
	app.processEvents();

	// Can load multiple meshes and projects, and also a camera view
	if(argc>1) {
		std::vector<QString> cameraViews;
		for (int i = 1; i < argc; ++i) {
			QString arg = QString::fromLocal8Bit(argv[i]);
			if(arg.endsWith("mlp",Qt::CaseInsensitive) || arg.endsWith("mlb",Qt::CaseInsensitive) || arg.endsWith("aln",Qt::CaseInsensitive) || arg.endsWith("out",Qt::CaseInsensitive) || arg.endsWith("nvm",Qt::CaseInsensitive))
				window->openProject(arg);
			else if(arg.endsWith("xml",Qt::CaseInsensitive))
				cameraViews.push_back(arg);
			else
				window->importMeshWithLayerManagement(arg);
		}

		// Load the view after everything else
		if (!cameraViews.empty()) {
			if (cameraViews.size() > 1)
				printf("Multiple views specified. Loading the last one.\n");
			window->readViewFromFile(cameraViews.back());
		}
	}
	//else 	if(filterObj->noEvent) window.open();
	return app.exec();
}

void handleCriticalError(const MLException& exc){

	QString message = "MeshLab was not able to start.\n";
	if (QString::fromStdString(exc.what()).contains("GLEW initialization failed")){
		message.append("Please check your Graphics drivers.\n");
	}
	message.append("\nError: " + QString::fromStdString(exc.what()));

	QMessageBox messageBox(
				QMessageBox::Critical,
				"Critical Error",
				message);
	messageBox.addButton(QMessageBox::Ok);

#ifdef _WIN32
	bool openGLProblem = QString::fromStdString(exc.what()).contains("GLEW initialization failed");
	QCheckBox *cb = nullptr;
	if (openGLProblem) {
		cb = new QCheckBox("Use CPU OpenGL and restart MeshLab");
		messageBox.setCheckBox(cb);
	}
#endif //_WIN32

	messageBox.exec();

#ifdef _WIN32
	if (openGLProblem && cb->isChecked()) {
		QMessageBox::StandardButton reply;
		reply = QMessageBox::question(
					nullptr, "Are you really sure?",
					"By accepting, you are disabling hardware acceleration for MeshLab.\n\n"
					"Before proceeding, you should check the default graphic card you are "
					"using (if a dedicated graphic card is available, be sure you are using "
					"it instead of the integrated one) and if the drivers could be updated. "
					"If none of there options are available, you can proceed disabling "
					"hardware acceleration for MeshLab.\n\n"
					"You can undo this operation by renaming the file 'opengl32.dll' to "
					"'opengl32sw.dll' inside the MeshLab folder.",
					QMessageBox::No|QMessageBox::Yes, QMessageBox::No);
		if (reply == QMessageBox::Yes) {
			//start a new process "UseCPUOpenGL.exe" to copy opengl32.dll
			SHELLEXECUTEINFO sei;

			ZeroMemory(&sei, sizeof(SHELLEXECUTEINFO));

			sei.cbSize = sizeof(SHELLEXECUTEINFO);
			sei.lpVerb = _T("runas");
			sei.lpFile = _T("UseCPUOpenGL.exe"); //obviously not the actual file name
			//but it can be substituted and will work just fine in windows 7
			sei.lpParameters = _T("1");

			ShellExecuteEx(&sei);
		}
	}
#endif //_WIN32
}
