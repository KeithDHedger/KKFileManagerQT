/*
 *
 * ©K. D. Hedger. Sat 12 Dec 11:43:55 GMT 2026 keithdhedger@gmail.com

 * This file (FileView.h) is part of KKFileManagerQT.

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

#ifndef _FILEVIEW_
#define _FILEVIEW_

#include "globals.h"

class FileViewClass : public QListView
{
	public:
		FileViewClass(MainWindowClass *mwc);
		~FileViewClass();

		HistoryClass			*history=NULL;
		QString				currentDirPath="/";
		QDir					thisDir;
		bool					showHidden=false;
		int					gridWid=96;
		int					gridHite=96;
		int					iconSize=48;

		void					populateList(bool addpath=false);

	private:
		MainWindowClass		*mainWindowClass=NULL;
		QIcon				symLinkEmblem;
		QStandardItemModel *filesModel;
		int					maxTextWid;
		bool					showThumbsInList=true;
		QIcon				getFileIcon(QString path);
};

#endif
