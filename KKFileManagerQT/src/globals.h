
#ifndef _GLOBALS_
#define _GLOBALS_

#include <QtWidgets>
#include <unistd.h>

#include "config.h"

#include "Utility.h"
class	UtilityClass;

#include "QT_RunExternalProc.h"
class	QT_RunExternalProc;

#define MAXIMAGESIZETOTHUMB 4000000

class	MainWindowClass;

#include "History.h"
class	HistoryClass;

#include "FileView.h"
enum		{ADDTABACT=10000,CLOSEACT,UPACT,BACKACT,FORWARDACT,COPYACT,PASTEACT,CUTACT,PREFSACT,HIDDENACT,QUITACT};

#include "Disks.h"
class	DisksClass;

#include "MainWindow.h"
enum		{COMPUTER=1000,HOME,DOCUMENTS,DESKTOP,TRASH,NETWORK};

extern	MainWindowClass *mainWindow;



#endif