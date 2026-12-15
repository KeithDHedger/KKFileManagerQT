
#ifndef _GLOBALS_
#define _GLOBALS_

#include <QtWidgets>

#include "config.h"

#include "QT_RunExternalProc.h"

#define MAXIMAGESIZETOTHUMB 4000000

#include "FileView.h"
enum		{ADDTABACT=10000,CLOSEACT,UPACT,QUITACT};

#include "Disks.h"
class	DisksClass;

#include "MainWindow.h"
class	MainWindowClass;
enum		{COMPUTER=1000,HOME,DOCUMENTS,DESKTOP,TRASH,NETWORK};

extern	MainWindowClass *mainWindow;



#endif