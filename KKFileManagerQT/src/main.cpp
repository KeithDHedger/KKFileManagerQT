

#include "globals.h"

int main(int argc, char **argv)
{
	QApplication	app(argc,argv);
	QSettings	settings("KDHedger",PACKAGE_NAME);
	int			retval;

	QIcon::setThemeSearchPaths(QStringList()<<QString("%1/icons").arg(DATADIR)<<QString("/usr/share/icons")<<QString("%1/.icons").arg(getenv("HOME"))<<QString("%1/../resources/icons").arg(getenv("PWD")));
	QIcon::setFallbackSearchPaths(QStringList()<<QString("%1/icons").arg(DATADIR)<<QString("/usr/share/icons")<<QString("%1/.icons").arg(getenv("HOME"))<<QString("%1/../resources/icons").arg(getenv("PWD")));
	QIcon::setFallbackThemeName("kkfmqticons");

	app.setApplicationName(PACKAGE_NAME);
	app.setApplicationVersion(PACKAGE_VERSION);

	mainWindow=new MainWindowClass("");



	mainWindow->show();

	retval=app.exec();

	delete mainWindow;
	return(retval);
}