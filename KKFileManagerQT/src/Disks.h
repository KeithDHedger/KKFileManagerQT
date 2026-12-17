/*
 *
 * ©K. D. Hedger. Fri 11 Dec 12:17:25 GMT 2026 keithdhedger@gmail.com

 * This file (Disks.h) is part of KKFileManagerQT.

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

#ifndef _DISKS_
#define _DISKS_

#include "globals.h"

struct	diskData
{
	QString		devName="";
	QString		mountPoint="";
	QString		label="";
	QString		fsType="";
	QPushButton	*btn=NULL;
	bool			mounted=false;
	bool			isValid=false;
	QString		isInternal="";
	bool			isOptical=false;
};

class DisksClass : public QObject
{
	public:
		DisksClass();
		~DisksClass();
		QMap<QString,diskData>	diskList;

		diskData					getDiskInfo(QString diskdev);
		void						getDisks(void);
		void						getNFSMounts(void);
		void						doMount(QString dataname);
		void						doUnMount(QString dataname);
		void						monitorMounts(void);
	private:
		QT_RunExternalProc		*extProc=NULL;
};

#endif
