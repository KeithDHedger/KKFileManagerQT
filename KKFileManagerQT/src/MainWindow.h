/*
 *
 * ©K. D. Hedger. Wed  9 Dec 12:53:05 GMT 2026 keithdhedger@gmail.com

 * This file (MainWindow.h) is part of KKFileManagerQT.

 * KKFileManagerQT is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.

 * KKFileManagerQT is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

 * You should have received a copy of the GNU General Public License
 * along with KKFileManagerQT.  If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef _MAINWINDOW_
#define _MAINWINDOW_

#include "globals.h"

static const char *customButtonStyleSheet="\
QPushButton:!checked {border:none;text-align:left;}\
QPushButton:checked {border:none;background-color:palette(highlight);text-align:left;}\
";

class MainWindowClass : public QMainWindow
{
	public:
		MainWindowClass(QString folderpath);
		~MainWindowClass();

		QTabWidget			*tabBar=NULL;
		QButtonGroup			*rootGroup=NULL;
		QLineEdit			*pathEdit=NULL;

		void					updateDevices(void);
		void					addTab(bool force=false);
		void					openInNewTab(QString path);

		QAction				*hiddenAct=NULL;
		QAction				*copyAct=NULL;
		QAction				*pasteAct=NULL;
	private:
		DisksClass			*disks=NULL;
		QActionGroup 		*mainActionGroup=NULL;
		QMenuBar				*mainMenuBar=NULL;
		QToolBar				*mainToolBar=NULL;
		QSplitter			*splitter=NULL;
		QStringList			pathsToBeCopied;

//places
		QVBoxLayout			*placesVLayout=NULL;
		QVBoxLayout			*devicesVLayout=NULL;
		QVBoxLayout			*bookmarksVLayout=NULL;

		void					clearLayout(QLayout *layout);
		void					buildMainGui(QString folderpath);
		void					setSideList(void);

//callbacks
		void					updatePlaces(void);
		void					updateBookmarks(void);
		void					doPlacesClicked(int id);

		void					setCallBacks(void);
};

#endif
