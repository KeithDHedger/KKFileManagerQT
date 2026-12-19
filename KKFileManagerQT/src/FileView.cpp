/*
 *
 * ©K. D. Hedger. Sat 12 Dec 11:43:55 GMT 2026 keithdhedger@gmail.com

 * This file (FileView.cpp) is part of KKFileManagerQT.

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

#include "FileView.h"

FileViewClass::~FileViewClass()
{
	delete this->history;
}

FileViewClass::FileViewClass(MainWindowClass *mwc)
{
	QString	ft;
	QString	shown;

	this->mainWindowClass=mwc;
	this->history=new HistoryClass;
	this->filesModel=new QStandardItemModel(this);
	this->setModel(filesModel);
	this->setViewMode(QListView::IconMode);
	this->setResizeMode(QListView::Adjust);
	this->setMovement(QListView::Snap);
	this->setIconSize(QSize(this->iconSize,this->iconSize));
	this->setWordWrap(true);
	this->setGridSize(QSize(this->gridWid,this->gridHite));
	this->setEditTriggers(QAbstractItemView::SelectedClicked);
	this->setSelectionMode(QAbstractItemView::ExtendedSelection);
	QObject::connect(this,&QListView::indexesMoved,[this](const QModelIndexList &indexes)
		{
			qDebug()<<"indexesMoved";
			this->setMovement(QListView::Snap);
		});

	this->setContextMenuPolicy(Qt::CustomContextMenu);
	QObject::connect(this,&QListView::customContextMenuRequested,[this](const QPoint &pos)
		{
			QModelIndex	index=this->indexAt(pos);
			QMenu		menu(this);
			QAction		*action;

			if(index.isValid()==false)
				{
					this->clearSelection();
					menu.addAction(this->mainWindowClass->hiddenAct);
					menu.addAction(this->mainWindowClass->pasteAct);
					menu.exec(mapToGlobal(pos));
					return;
				}

			action=menu.addAction("Open In New Tab");
			QObject::connect(action,&QAction::triggered,[this,&index]()
				{
					this->mainWindowClass->openInNewTab(index.data(Qt::UserRole).toString());
				});

			//action=menu.addAction("Open In New Tab");
			menu.addAction(this->mainWindowClass->copyAct);
			menu.addAction(this->mainWindowClass->pasteAct);
			//QObject::connect(action,&QAction::triggered,[this,&index]()
			//	{
			//		this->mainWindowClass->openInNewTab(index.data(Qt::UserRole).toString());
			//	});

//					action=menu.addAction("Open In New Window");//TODO
// 					QObject::connect(action,&QAction::triggered,[this,button]()
//						{
//							qDebug()<<"Open In New Window TODO...";
//						});
			menu.exec(mapToGlobal(pos));
		});

	QObject::connect(this,&QListView::doubleClicked,[this](const QModelIndex &index)
		{
			//qDebug()<<"double clicked"<<index.data(Qt::UserRole).toString();
			if(QFileInfo(index.data(Qt::UserRole).toString()).isDir()==true)
				{
					this->currentDirPath=index.data(Qt::UserRole).toString();
					this->populateList(true);
					QString str=QFileInfo(this->currentDirPath).fileName();
					if(str=="/")//TODO//
						mainWindow->tabBar->setTabText(mainWindow->tabBar->currentIndex(),"/");
					else
						mainWindow->tabBar->setTabText(mainWindow->tabBar->currentIndex(),str);
				}
			else
				{
					QT_RunExternalProc	procs;

					procs.sync=false;
					procs.runCommandsInShell(QString("xdg-open '%1'").arg(index.data(Qt::UserRole).toString()));
				}
		});

	ft.fill('X',this->gridWid);

	QFontMetrics metrics(qApp->font());
	shown=metrics.elidedText(ft,Qt::ElideRight,this->gridWid);
	this->maxTextWid=shown.length()-1;
	this->symLinkEmblem=QIcon::fromTheme("emblem-symbolic-link");

	this->populateList();
}

QIcon FileViewClass::getFileIcon(QString path)
{
	if(QFileInfo::exists(path)==false)
		return(QIcon::fromTheme("application-octet-stream"));

	QIcon				icon;
	QMimeDatabase		db;
	QString				realpath(QFileInfo(path).canonicalFilePath());
    QMimeType			type=db.mimeTypeForFile(realpath);

//qDebug()<<path<<type.name()<<type.iconName();
	if(type.name().compare("application/x-desktop")==0)
		{
			QIcon::setFallbackSearchPaths(QIcon::fallbackSearchPaths() << "/usr/share/pixmaps");
			QSettings df(realpath,QSettings::IniFormat);
			icon=QIcon::fromTheme(df.value("Desktop Entry/Icon").toString());
		}
	else
		{
			if(type.name().contains("image"))
				{
					if((QFileInfo(path).size()<MAXIMAGESIZETOTHUMB) && (this->showThumbsInList==true))
						icon=QIcon(path);
					else
						icon=QIcon::fromTheme(type.iconName(),QIcon::fromTheme("image-x-generic"));
				}
			else if(type.name().startsWith("audio"))
				icon=QIcon::fromTheme("audio-x-generic");
			else if(type.name().startsWith("text"))
				icon=QIcon::fromTheme("text-x-generic");
			else if(type.name().startsWith("video"))
				icon=QIcon::fromTheme("video-x-generic");
			else if(type.name().contains("compressed"))
				icon=QIcon::fromTheme("package-x-generic");
			else
				icon=QIcon::fromTheme(type.iconName());
		}

	if(icon.isNull()==true)
		{
			if(type.name().startsWith("audio"))
				icon=QIcon::fromTheme("audio-x-generic");
			else if(type.name().startsWith("text"))
				icon=QIcon::fromTheme("text-x-generic");
			else if(type.name().startsWith("video"))
				icon=QIcon::fromTheme("video-x-generic");
			else if(type.name().contains("compressed"))
				icon=QIcon::fromTheme("package-x-generic");
			else if(type.name().contains("executable"))
				icon=QIcon::fromTheme("application-x-executable");
			else
				icon=QIcon::fromTheme("inode-x-empty");
		}

	if(QFileInfo(path).isSymLink()==true)
		{
			int sze=this->iconSize;
			QPixmap result=icon.pixmap(QSize(sze,sze));
			QPainter painter(&result);
			this->symLinkEmblem.paint(&painter,QRect(0,sze*2/3,sze/3,sze/3));
			icon=QIcon(result);
		}

	return(icon);
}

void FileViewClass::populateList(bool addpath)
{
	QString			tstr;
	QStandardItem	*si;
	QDir::Filters	filts;

	this->filesModel->clear();
	this->thisDir.setPath(this->currentDirPath);
	this->mainWindowClass->pathEdit->setText(this->currentDirPath);
	this->thisDir.setNameFilters({"*"});
	filts=QDir::AllEntries|QDir::NoDotAndDotDot|QDir::CaseSensitive|QDir::System;
	if(this->showHidden==true)
		filts|=QDir::Hidden;
	this->thisDir.setFilter(filts);
	this->thisDir.setSorting(QDir::DirsFirst|QDir::Name);
	QFileInfoList files=this->thisDir.entryInfoList(QStringList()<<"*");
	for(const QFileInfo &info:files)
		{
			tstr=QString("%1").arg(info.fileName());
			tstr=tstr.left(this->maxTextWid)+"\n"+tstr.mid(this->maxTextWid);
			QIcon icon=this->getFileIcon(info.filePath());
			si=new QStandardItem(icon,tstr);
			si->setData(info.filePath(),Qt::UserRole);
			this->filesModel->appendRow(si);
		}
	if(addpath==true)
		this->history->addPath(this->currentDirPath);
}