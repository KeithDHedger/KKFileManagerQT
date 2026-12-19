/*
 *
 * ©K. D. Hedger. Wed  9 Dec 12:53:05 GMT 2026 keithdhedger@gmail.com

 * This file (MainWindow.cpp) is part of KKFileManagerQT.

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

#include "MainWindow.h"

MainWindowClass::~MainWindowClass()
{
	QSettings	settings("KDHedger",PACKAGE_NAME);

	settings.setValue("geometry",this->saveGeometry());
	delete this->disks;
}

MainWindowClass::MainWindowClass(QString folderpath)
{
	QSettings	settings("KDHedger",PACKAGE_NAME);

	this->disks=new DisksClass;

	this->mainActionGroup=new QActionGroup(this);
	this->mainActionGroup->setExclusive(false);

	this->rootGroup=new QButtonGroup(this);
	this->rootGroup->setExclusive(true);
	QObject::connect(this->rootGroup,&QButtonGroup::idClicked,[this](int id)
		{
			this->doPlacesClicked(id);
		});

	this->pathEdit=new QLineEdit("",this);
	this->buildMainGui(folderpath);
	this->restoreGeometry(settings.value("geometry").toByteArray());
}

void MainWindowClass::doPlacesClicked(int id)
{
	FileViewClass	*fc;
	//qDebug()<<"id:"<<id;
	if(id>=2000)
		{
//			qDebug()<<this->rootGroup->button(id)->property("userData");
			diskData data=this->disks->diskList[this->rootGroup->button(id)->property("userData").toString()];
//			qDebug()<<data.devName;
//			qDebug()<<data.mountPoint;
//			qDebug()<<data.label;
//			qDebug()<<data.fsType;
//			qDebug()<<data.mounted;
//			qDebug()<<data.isValid;
			if(data.isValid==true && data.mounted==true)
				{
					//if(this->tabBar->count()==0)
					this->addTab();

					fc=static_cast<FileViewClass*>(this->tabBar->currentWidget());
					fc->currentDirPath=data.mountPoint;
					if(fc->currentDirPath=="/")
						this->tabBar->setTabText(this->tabBar->currentIndex(),"/");
					else
						this->tabBar->setTabText(this->tabBar->currentIndex(),QFileInfo(fc->currentDirPath).fileName());
					fc->populateList();
				}
			return;
		}
	switch(id)
		{
			case TRASH:
				qDebug()<<"do TRASH";
				break;
			case NETWORK:
				qDebug()<<"do NETWORK";
				break;
			default:
				{		
					//if(this->tabBar->count()==0)
					this->addTab();

					fc=static_cast<FileViewClass*>(this->tabBar->currentWidget());
					fc->currentDirPath=this->rootGroup->button(id)->property("userData").toString();
					if(fc->currentDirPath=="/")
						this->tabBar->setTabText(this->tabBar->currentIndex(),"/");
					else
						this->tabBar->setTabText(this->tabBar->currentIndex(),QFileInfo(fc->currentDirPath).fileName());
					fc->populateList();
				}
		}
}

void MainWindowClass::updatePlaces(void)
{
	QPushButton	*btn;
	QVector<QPushButton*> buttons;

//computer
	btn=new QPushButton(QIcon::fromTheme("computer"),"Computer");
	btn->setCheckable(true);
	btn->setIconSize(QSize(32,32));
	btn->setStyleSheet(customButtonStyleSheet);
	btn->setProperty("userData","/");
	buttons.push_back(btn);
	this->rootGroup->addButton(btn,COMPUTER);
	this->placesVLayout->addWidget(btn);

	btn=new QPushButton(QIcon::fromTheme("user-home"),QDir::home().dirName());
	btn->setCheckable(true);
	btn->setIconSize(QSize(32,32));
	btn->setStyleSheet(customButtonStyleSheet);
	btn->setProperty("userData",QDir::homePath());
	buttons.push_back(btn);
	this->rootGroup->addButton(btn,HOME);
	this->placesVLayout->addWidget(btn);

	btn=new QPushButton(QIcon::fromTheme("folder-documents"),QFileInfo(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)).fileName());
	btn->setCheckable(true);
	btn->setIconSize(QSize(32,32));
	btn->setStyleSheet(customButtonStyleSheet);
	btn->setProperty("userData",QFileInfo(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)).filePath());
	buttons.push_back(btn);
	this->rootGroup->addButton(btn,DOCUMENTS);
	this->placesVLayout->addWidget(btn);

	btn=new QPushButton(QIcon::fromTheme("desktop"),QFileInfo(QStandardPaths::writableLocation(QStandardPaths::DesktopLocation)).fileName());
	btn->setCheckable(true);
	btn->setIconSize(QSize(32,32));
	btn->setStyleSheet(customButtonStyleSheet);
	btn->setProperty("userData",QFileInfo(QStandardPaths::writableLocation(QStandardPaths::DesktopLocation)).filePath());
	buttons.push_back(btn);
	this->rootGroup->addButton(btn,DESKTOP);
	this->placesVLayout->addWidget(btn);

	btn=new QPushButton(QIcon::fromTheme("user-trash"),"Trash");
	btn->setCheckable(true);
	btn->setIconSize(QSize(32,32));
	btn->setStyleSheet(customButtonStyleSheet);
	buttons.push_back(btn);
	this->rootGroup->addButton(btn,TRASH);
	this->placesVLayout->addWidget(btn);

	btn=new QPushButton(QIcon::fromTheme("network"),"Network");
	btn->setCheckable(true);
	btn->setIconSize(QSize(32,32));
	btn->setStyleSheet(customButtonStyleSheet);
	buttons.push_back(btn);
	this->rootGroup->addButton(btn,NETWORK);
	this->placesVLayout->addWidget(btn);

	for(QPushButton *button:buttons)
		{
			button->setContextMenuPolicy(Qt::CustomContextMenu);
			QObject::connect(button,&QWidget::customContextMenuRequested,[this,button](const QPoint &pos)
				{
					QMenu	menu(this);
					QAction	*action;

					action=menu.addAction("Open In New Tab");
					QObject::connect(action,&QAction::triggered,[this,button]()
						{
							this->openInNewTab(button->property("userData").toString());
						});
					action=menu.addAction("Open In New Window");
 					QObject::connect(action,&QAction::triggered,[this,button]()
						{
							qDebug()<<"Open In New Window TODO...";
						});
					menu.exec(button->mapToGlobal(pos));
				});
		}
}

void MainWindowClass::clearLayout(QLayout *layout)
{
	while(QLayoutItem *item=layout->takeAt(0))
		{
			if(QWidget *widget=item->widget())
				widget->deleteLater();
			delete item;
		}
}

void MainWindowClass::updateDevices(void)
{
	QPushButton	*btn;
	QMenu		*menu;
	int			buttonid=COMPUTER+1000;

	this->clearLayout(this->devicesVLayout);
	this->disks->diskList.clear();
	this->disks->getDisks();
	this->disks->getNFSMounts();

	for(diskData &data : this->disks->diskList)
		{
			QString text;
			
			if(data.mounted==false)
				text=data.devName+" ("+data.label+" )";
			else
				text=data.label;
			if(data.mountPoint=="/")
				continue;
			QString iconname="drive-harddisk";
			if(data.isInternal=="0")
				{
					if(data.isOptical==true)
						iconname="drive-optical";
					else
						iconname="drive-harddisk-usb";
				}
			if(data.fsType=="NFS")
				iconname="network";
			if(data.fsType=="SSHFS")
				iconname="drive-removable-media";
		
			//qDebug()<<data.devName<<data.label<<data.isInternal<<data.isOptical;
			btn=new QPushButton(QIcon::fromTheme(iconname),text);
			btn->setIconSize(QSize(32,32));
			btn->setStyleSheet(customButtonStyleSheet);
			btn->setCheckable(true);
			data.btn=btn;
			btn->setProperty("userData",data.devName);
			this->rootGroup->addButton(btn,buttonid++);
			this->devicesVLayout->addWidget(btn);
			
			menu=new QMenu(btn);
			menu->addAction("Mount");
			menu->addAction("Mount In New Tab");
			menu->addAction("Unmount");
			menu->addAction("Eject");//TODO//
			btn->setContextMenuPolicy(Qt::CustomContextMenu);
			QObject::connect(btn,&QPushButton::customContextMenuRequested,[this,btn,menu](const QPoint &pos)
				{
					QAction *act=menu->exec(btn->mapToGlobal(pos));
					if(act==NULL)
						return;
					if(act->text()=="Mount")
						{
							this->disks->doMount(btn->property("userData").toString());
						}
					else if(act->text()=="Mount In New Tab")//TODO//HHHMMMmmmmm
						{
							this->addTab(true);
							this->disks->doMount(btn->property("userData").toString());
						}
					else if(act->text()=="Unmount")
						{
							this->disks->doUnMount(btn->property("userData").toString());
						}
				});
		}
}

void MainWindowClass::updateBookmarks(void)
{
}

void MainWindowClass::setSideList(void)
{
//places
	this->updatePlaces();
//devices
	this->updateDevices();
//bookmarks
	this->updateBookmarks();
}

void MainWindowClass::buildMainGui(QString folderpath)
{
	QSettings		prefs("KDHedger",PACKAGE_NAME);
	QVBoxLayout		*windowvlayout=new QVBoxLayout;
	QVBoxLayout		*sidevlayout=new QVBoxLayout;
	QWidget			*splitterwrapper;
	QWidget			*centralwidget;
	QScrollArea		*scroll;
	QMenu			*amainmenu;
	QAction 			*act;
	//QWidget			*stretchwidg;
	FileViewClass	*fc;

	this->setWindowTitle(folderpath);

	this->tabBar=new QTabWidget(this);
	this->tabBar->setTabsClosable(true);
	this->tabBar->setMovable(true);
	this->splitter=new QSplitter(Qt::Horizontal);

	fc=new FileViewClass(this);
	//this->tabBar->addTab(fc,fc->currentDirPath);
	this->addTab(true);

	sidevlayout->setContentsMargins(0,0,0,0);

//places
	sidevlayout->addWidget(new QLabel("Places",this),0);
	this->placesVLayout=new QVBoxLayout;
	this->placesVLayout->setContentsMargins(0,0,0,0);
	sidevlayout->addLayout(this->placesVLayout);

//devices
	sidevlayout->addWidget(new QLabel("Devices",this));
	this->devicesVLayout=new QVBoxLayout;
	this->devicesVLayout->setContentsMargins(0,0,0,0);
	sidevlayout->addLayout(this->devicesVLayout);

//bookmarks
	sidevlayout->addWidget(new QLabel("Bookmarks",this));
	this->bookmarksVLayout=new QVBoxLayout;
	this->bookmarksVLayout->setContentsMargins(0,0,0,0);
	sidevlayout->addLayout(this->bookmarksVLayout);

	sidevlayout->addStretch(100);//push to top

	splitterwrapper=new QWidget(this);
	sidevlayout->setContentsMargins(0,0,0,0);
	splitterwrapper->setLayout(sidevlayout);

	scroll=new QScrollArea;
	scroll->setWidgetResizable(true);
	scroll->setWidget(splitterwrapper);
	scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
	scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);

	splitter->addWidget(scroll);

	splitter->addWidget(this->tabBar);
	splitter->setStretchFactor(0,1);
	splitter->setStretchFactor(1,4);
	splitter->restoreState(prefs.value("splittersize").toByteArray());

	this->setSideList();

	centralwidget=new QWidget(this);
	windowvlayout->addWidget(splitter);
	centralwidget->setLayout(windowvlayout);

	this->setCentralWidget(centralwidget);

	this->mainMenuBar=new QMenuBar;
	this->mainToolBar=new QToolBar(this);
	this->addToolBar(this->mainToolBar);
	this->setMenuBar(this->mainMenuBar);

//file menu
	amainmenu=new QMenu("&File",this);
	mainMenuBar->addMenu(amainmenu);

	act=new QAction(QIcon(QIcon::fromTheme("tab-new")),"New Tab",amainmenu);
	act->setData(ADDTABACT);
	mainActionGroup->addAction(act);
	amainmenu->addAction(act);
	this->mainToolBar->addAction(act);

	act=new QAction(QIcon(QIcon::fromTheme("window-close")),"Close Tab",amainmenu);
	act->setData(CLOSEACT);
	mainActionGroup->addAction(act);
	amainmenu->addAction(act);

	amainmenu->addSeparator();

	QAction *quitact=new QAction(QIcon(QIcon::fromTheme("application-exit")),"Quit",amainmenu);
	quitact->setData(QUITACT);
	mainActionGroup->addAction(quitact);
	amainmenu->addAction(quitact);

//edit menu
	amainmenu=new QMenu("&Edit",this);
	mainMenuBar->addMenu(amainmenu);

	act=new QAction(QIcon(QIcon::fromTheme("edit-cut")),"Cut",amainmenu);
	act->setData(CUTACT);
	mainActionGroup->addAction(act);
	amainmenu->addAction(act);

	copyAct=new QAction(QIcon(QIcon::fromTheme("edit-copy")),"Copy",amainmenu);
	copyAct->setData(COPYACT);
	mainActionGroup->addAction(copyAct);
	amainmenu->addAction(copyAct);

	pasteAct=new QAction(QIcon(QIcon::fromTheme("edit-paste")),"Paste",amainmenu);
	pasteAct->setData(PASTEACT);
	mainActionGroup->addAction(pasteAct);
	amainmenu->addAction(pasteAct);

	act=new QAction(QIcon(QIcon::fromTheme("edit-paste")),"Paste",amainmenu);
	act->setData(PASTEACT);
	mainActionGroup->addAction(act);
	amainmenu->addAction(act);

	amainmenu->addSeparator();

	act=new QAction(QIcon(QIcon::fromTheme("preferences-desktop-theme")),"Preferences",amainmenu);
	act->setData(PREFSACT);
	mainActionGroup->addAction(act);
	amainmenu->addAction(act);

//view menu
	amainmenu=new QMenu("&View",this);
	mainMenuBar->addMenu(amainmenu);
	hiddenAct=new QAction("Show Hidden",amainmenu);
	hiddenAct->setCheckable(true);
	hiddenAct->setChecked(false);
	hiddenAct->setData(HIDDENACT);
	mainActionGroup->addAction(hiddenAct);
	amainmenu->addAction(hiddenAct);

//go menu
//up
	amainmenu=new QMenu("&Go",this);
	mainMenuBar->addMenu(amainmenu);

	act=new QAction(QIcon(QIcon::fromTheme("go-up")),"Go Up",amainmenu);
	act->setData(UPACT);
	mainActionGroup->addAction(act);
	amainmenu->addAction(act);
	this->mainToolBar->addAction(act);
//back
	act=new QAction(QIcon(QIcon::fromTheme("go-previous")),"Go Back",amainmenu);
	act->setData(BACKACT);
	mainActionGroup->addAction(act);
	amainmenu->addAction(act);
	this->mainToolBar->addAction(act);
//forward
	act=new QAction(QIcon(QIcon::fromTheme("go-next")),"Go Next",amainmenu);
	act->setData(FORWARDACT);
	mainActionGroup->addAction(act);
	amainmenu->addAction(act);
	this->mainToolBar->addAction(act);

	this->mainToolBar->addWidget(this->pathEdit);
	this->mainToolBar->addSeparator();

	////stretchwidg=new QWidget(this->mainToolBar);
	////stretchwidg->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Preferred);
	////this->mainToolBar->addWidget(stretchwidg);
	this->mainToolBar->addAction(quitact);

	this->setCallBacks();	
	this->disks->monitorMounts();
	delete fc;
}

void MainWindowClass::setCallBacks(void)
{

//main
	QObject::connect(this->splitter,&QSplitter::splitterMoved,[this](int pos,int index)
		{
			QSettings	prefs("KDHedger",PACKAGE_NAME);
			prefs.setValue("splittersize",this->splitter->saveState());
		});

	QObject::connect(this->pathEdit,&QLineEdit::returnPressed,[this]()
		{
			FileViewClass	*fc;
			QString			whereto=this->pathEdit->text();

			this->addTab();
			fc=static_cast<FileViewClass*>(this->tabBar->currentWidget());
			fc->currentDirPath=whereto;
			fc->populateList(true);
			if(fc->currentDirPath=="/")
				this->tabBar->setTabText(this->tabBar->currentIndex(),"/");
			else
				this->tabBar->setTabText(this->tabBar->currentIndex(),QFileInfo(fc->currentDirPath).fileName());			
		});

//tabs
	QObject::connect(this->tabBar,&QTabWidget::tabCloseRequested,[this](int index)
		{
			FileViewClass	*fc;
			fc=static_cast<FileViewClass*>(this->tabBar->widget(index));
			this->tabBar->removeTab(index);
			delete fc;
		});
	QObject::connect(this->tabBar,&QTabWidget::currentChanged,[this](int index)
		{
			FileViewClass	*fc;
			fc=static_cast<FileViewClass*>(this->tabBar->widget(index));
			this->hiddenAct->setChecked(fc->showHidden);
		});

//actions
	QObject::connect(this->mainActionGroup,&QActionGroup::triggered,[this](QAction *action)
		{
			switch(action->data().toInt())
				{
					case COPYACT:
						{
							FileViewClass	*fc;
							fc=static_cast<FileViewClass*>(this->tabBar->currentWidget());
							if(fc==NULL)
								break;
							const QModelIndexList indexes=fc->selectionModel()->selectedIndexes();
							this->pathsToBeCopied.clear();
							for(const QModelIndex &index : indexes)
								{
									const QString text=index.data(Qt::UserRole).toString();
									this->pathsToBeCopied<<text;
								}
						}
						break;
					case PASTEACT:
						{
							UtilityClass 	uc;
							FileViewClass	*fc;
							QString			dest;
							fc=static_cast<FileViewClass*>(this->tabBar->currentWidget());
							if(fc==NULL)
								break;

							if(fc->selectionModel()->selectedIndexes().isEmpty()==true)
								dest=fc->currentDirPath;
							else
								{
									const QModelIndex index=fc->selectionModel()->currentIndex();
									dest=index.data(Qt::UserRole).toString();
								}
							
							for(const QString &path : this->pathsToBeCopied)
								{
									QPair[fileCount,folderCount]=uc.countEntries(path);
									
									qDebug()<<path<<fileCount<<folderCount<<dest;

								}
							uc.copyFileDialog(this->pathsToBeCopied,dest);
							fc->populateList();
						}
						break;
					case HIDDENACT:
						{
							FileViewClass	*fc;
							fc=static_cast<FileViewClass*>(this->tabBar->currentWidget());
							if(fc==NULL)
								break;
							fc->showHidden=!fc->showHidden;
							fc->populateList();
							this->hiddenAct->setChecked(fc->showHidden);
						}
						break;
					case PREFSACT:
						break;
					case FORWARDACT:
					case BACKACT:
						{
							FileViewClass	*fc;
							fc=static_cast<FileViewClass*>(this->tabBar->currentWidget());
							if(action->data().toInt()==FORWARDACT)
								fc->currentDirPath=fc->history->goForward();
							else
								fc->currentDirPath=fc->history->goBack();
							fc->populateList(false);
							if(fc->currentDirPath=="/")
								this->tabBar->setTabText(this->tabBar->currentIndex(),"/");
							else
								this->tabBar->setTabText(this->tabBar->currentIndex(),QFileInfo(fc->currentDirPath).fileName());
						}
						break;
					case UPACT:
						{
							FileViewClass	*fc;
							fc=static_cast<FileViewClass*>(this->tabBar->currentWidget());
							fc->currentDirPath=QFileInfo(fc->currentDirPath).path();
							fc->populateList(true);
							if(fc->currentDirPath=="/")
								this->tabBar->setTabText(this->tabBar->currentIndex(),"/");
							else
								this->tabBar->setTabText(this->tabBar->currentIndex(),QFileInfo(fc->currentDirPath).fileName());
						}
						break;
					case ADDTABACT:
						this->addTab(true);
						
						break;
					case CLOSEACT:
						{
							FileViewClass	*fc;
							fc=static_cast<FileViewClass*>(this->tabBar->currentWidget());
							this->tabBar->removeTab(this->tabBar->currentIndex());
							delete fc;
						}
						break;
					case QUITACT:
						qApp->exit();
						break;
				}
		});
}

void MainWindowClass::addTab(bool force)
{
	FileViewClass	*fc;
	QString			cwd="/";

	if(this->tabBar->count()>0 && force==false)
		return;

	if(this->tabBar->count()>0)
		cwd=static_cast<FileViewClass*>(this->tabBar->currentWidget())->currentDirPath;

	fc=new FileViewClass(this);
	fc->currentDirPath=cwd;
	cwd=QFileInfo(cwd).fileName();
	if(cwd.isEmpty()==true)
		cwd="/";
	this->tabBar->addTab(fc,cwd);
	fc->populateList(true);
	this->tabBar->setCurrentIndex(this->tabBar->count()-1);

//	qDebug()<<fc->viewport();
//	QWidget *vp=fc->viewport();
//	vp->setContextMenuPolicy(Qt::CustomContextMenu);
//	QObject::connect(fc,&QListView::customContextMenuRequested,[this](const QPoint &pos)
//		{
//			qDebug()<<"vp";
//		});
}

void MainWindowClass::openInNewTab(QString path)
{
	FileViewClass	*fc;

	this->addTab(true);
	fc=static_cast<FileViewClass*>(this->tabBar->currentWidget());
	fc->currentDirPath=path;
	if(fc->currentDirPath=="/")
		this->tabBar->setTabText(this->tabBar->currentIndex(),"/");
	else
		this->tabBar->setTabText(this->tabBar->currentIndex(),QFileInfo(fc->currentDirPath).fileName());

	fc->history->clear();
	fc->populateList(true);
}

