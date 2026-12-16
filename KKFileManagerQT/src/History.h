/*
 *
 * ©K. D. Hedger. Wed 16 Dec 13:01:51 GMT 2026 keithdhedger@gmail.com

 * This file (History.h) is part of KKFileManagerQT.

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

#ifndef _HISTORY_
#define _HISTORY_

#include "globals.h"

class HistoryClass : public QObject
{
	public:
		HistoryClass();
		~HistoryClass();

		void				addPath(QString path);
		QString			goBack(void);
		QString			goForward(void);
		void				clear(void);

	private:
		QVector<QString>	stack;
		int				pos=0;
};

#endif
