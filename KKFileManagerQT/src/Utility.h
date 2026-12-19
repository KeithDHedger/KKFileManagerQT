/*
 *
 * ©K. D. Hedger. Sat 19 Dec 15:34:34 GMT 2026 keithdhedger@gmail.com

 * This file (Utility.h) is part of KKFileManagerQT.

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

#ifndef _UTILITY_
#define _UTILITY_

#include "globals.h"

class UtilityClass : public QObject
{
	using CC_Callback=std::function<void(QString)>;

	public:
		UtilityClass();
		~UtilityClass();

		static QString			titleCaseString(QString str);

		void						connectCBByName(QStringView name,CC_Callback cb);
		void						copyFileDialog(QStringList src,QString dst);

		//void DropFilter(QObject *parent=nullptr) : QObject(parent){};
//file copy
		QPair<quint64,quint64>	countEntries(const QString &path);

	private:
//general
		QMap<int,CC_Callback>	cbByName;
		bool						eventFilter(QObject *watched,QEvent *event) override;
		void						triggerCallbackByName(QStringView name,QString txt);

//file copy
		QDialog					*dialog=NULL;
		QProgressBar				*fileProgress=NULL;
		bool						copyLikeCpNoDereference(const QString &src, const QString &dst,QString *error=nullptr);
		bool						copyFolder(const QString &source, const QString &destination);
		bool						doCopyFile(QString src,QString dst);
	
QStringList errors;
qint64 copiedBytes = 0;
qint64 totalBytes = 0;
int totfilesandfolders=0;
int totcnt=0;
qint64 bufferSize = 32768;


};

#endif
