/*
 *
 * ©K. D. Hedger. Wed 16 Dec 13:01:51 GMT 2026 keithdhedger@gmail.com

 * This file (History.cpp) is part of KKFileManagerQT.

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

#include "History.h"

HistoryClass::~HistoryClass()
{
}

HistoryClass::HistoryClass()
{
}

void HistoryClass::addPath(QString path)
{
	if(this->pos!=this->stack.count()-1)
		{
			while(this->stack.count()>this->pos+1)
			this->stack.pop_back();
		}
	this->stack.append(path);
	this->pos=this->stack.count()-1;
}

QString HistoryClass::goBack(void)
{
	QString retval="";

	this->pos--;
	if(this->pos<0)
		this->pos=0;
	retval=this->stack.at(this->pos);

	return(retval);
}

QString HistoryClass::goForward(void)
{
	QString retval="";
	this->pos++;
	if(this->pos>this->stack.count()-1)
		this->pos=this->stack.count()-1;
	retval=this->stack.at(this->pos);

	return(retval);
}

void HistoryClass::clear(void)
{
	this->pos=0;
	this->stack.clear();
}