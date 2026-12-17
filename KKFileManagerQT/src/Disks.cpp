/*
 *
 * ©K. D. Hedger. Fri 11 Dec 12:17:25 GMT 2026 keithdhedger@gmail.com

 * This file (Disks.cpp) is part of KKFileManagerQT.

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

#include "Disks.h"

DisksClass::~DisksClass()
{
	delete this->extProc;
}

DisksClass::DisksClass()
{
	this->extProc=new QT_RunExternalProc;
}

void DisksClass::monitorMounts(void)
{
	//qDebug()<<"Running async monitor...";
	extProc->connectCB([this](QString msg)
		{
			mainWindow->updateDevices();
			//qDebug().noquote()<<msg;
		});
	extProc->runAsync("findmnt",{"--poll"});
}

void DisksClass::doMount(QString dataname)
{
	QStringList			tsl;
	QT_RunExternalProc	procs;
	FileViewClass		*fc;

	diskData data=this->diskList[dataname];
	tsl=QStringList()<<QString("udevil mount %1").arg(dataname);

	if(procs.setCommands(tsl)==true)
		procs.runCommands();

	mainWindow->updateDevices();
	data=this->diskList[dataname];
	mainWindow->addTab();
	fc=static_cast<FileViewClass*>(mainWindow->tabBar->currentWidget());
	fc->currentDirPath=data.mountPoint;
	if(fc->currentDirPath=="/")
		mainWindow->tabBar->setTabText(mainWindow->tabBar->currentIndex(),"/");
	else
		mainWindow->tabBar->setTabText(mainWindow->tabBar->currentIndex(),QFileInfo(fc->currentDirPath).fileName());
	fc->populateList();
	data.btn->click();
}

void DisksClass::doUnMount(QString dataname)
{
	QStringList			tsl;
	QT_RunExternalProc	procs;

	diskData data=this->diskList[dataname];
	tsl=QStringList()<<QString("udevil umount '%1'").arg(data.mountPoint);
//qDebug().noquote()<<tsl;
	if(procs.setCommands(tsl)==true)
		procs.runCommands();

	mainWindow->updateDevices();
	mainWindow->rootGroup->button(HOME)->click();
}

diskData DisksClass::getDiskInfo(QString diskdev)
{
	diskData				data;
	QT_RunExternalProc	procs;
	QStringList			tsl=QStringList()<<QString("udevil info %1").arg(diskdev);

	if(procs.setCommands(tsl)==true)
		{
			QString					infostr=procs.runCommands().trimmed();
			QString					input=infostr;
			QRegularExpression		re;
			QRegularExpressionMatch	match;

			re.setPatternOptions(QRegularExpression::MultilineOption|QRegularExpression::InvertedGreedinessOption);

//partition table
			re.setPattern(R"RX(^\s*partition table:\s*$)RX");
			match=re.match(input);
			if(match.hasMatch())
				return(data);

//useage
			re.setPattern(R"RX(^\s*usage:\s*(.*)$)RX");
			match=re.match(input);
			if(match.hasMatch())
   				if(match.captured(1).trimmed()!="filesystem")
   					return(data);
   			data.isValid=true;

//internal
			re.setPattern(R"RX(^\s*system internal:\s*(.*)$)RX");
			match=re.match(input);
			if(match.hasMatch())
				data.isInternal=match.captured(1).trimmed();
//optical
			re.setPattern(R"RX(^\s*optical disc:\s*$)RX");
			match=re.match(input);
			if(match.hasMatch())
				data.isOptical=true;

//device
   			re.setPattern(R"RX(^\s*device-file:\s*(.*)$)RX");
			match=re.match(input);
			if(match.hasMatch())
				data.devName=match.captured(1).trimmed();
//is mounted
   			re.setPattern(R"RX(^\s*is mounted:\s*(.*)$)RX");
			match=re.match(input);
			if(match.hasMatch())
				{
					if(match.captured(1).trimmed()=="0")
						data.mounted=false;
					else
						data.mounted=true;
				}
//mountpoint
   			re.setPattern(R"RX(^\s*mount paths:\s*(.*)$)RX");
			match=re.match(input);
			if(match.hasMatch())
				data.mountPoint=match.captured(1).trimmed();
//label
   			re.setPattern(R"RX(^\s*label:\s*(.*)$)RX");
			match=re.match(input);
			if(match.hasMatch())
				data.label=match.captured(1).trimmed();
			if(data.mountPoint.isEmpty()==false && data.label.isEmpty()==true)
				data.label=QFileInfo(data.mountPoint).fileName();
//fstype
   			re.setPattern(R"RX(^\s*type:\s*(.*)$)RX");
			match=re.match(input);
			if(match.hasMatch())
				data.fsType=match.captured(1).trimmed();
		}
	return data;
}

void DisksClass::getDisks(void)
{
	diskData		data;
	QDir			blockdir("/sys/class/block");
    
// Get all entries in /sys/class/block
	QStringList entries=blockdir.entryList(QDir::Dirs|QDir::NoDotAndDotDot);

	for(const QString &device : entries)
		{
        // Filter out loop devices (e.g., loop0, loop1)
			if (device.startsWith("loop")) continue;//TODO//

			data=this->getDiskInfo("/dev/"+device);
			if(data.isValid==false)
				continue;
//					qDebug().noquote()<<">>>"<<data.devName<<"<<<";
//					qDebug().noquote()<<">>>"<<data.mountPoint<<"<<<";
//					qDebug().noquote()<<">>>"<<data.label<<"<<<";
//					qDebug().noquote()<<">>>"<<data.fsType<<"<<<";
//					qDebug().noquote()<<">>>"<<data.mounted<<"<<<";
//					qDebug().noquote()<<">>>"<<data.btn<<"<<<";
//					qDebug().noquote()<<">>>"<<data.isValid<<"<<<";
			this->diskList[data.devName]=data;
		}
}

void DisksClass::getNFSMounts(void)
{
	QFile	inputFile("/etc/mtab");

	if(inputFile.open(QIODevice::ReadOnly|QIODevice::Text))
		{
			QTextStream in(&inputFile);
			while(true)
				{
					QString line=in.readLine();

					if(line.isNull())
						break;
					if(line.contains("nfs4") || (line.contains("fuse.sshfs")))
						{
							QRegularExpression		re;
							QRegularExpressionMatch	match;
							re.setPattern(R"RX(([[:digit:]\.]*:[^ ]*).([^ ]*).*)RX");
							match=re.match(line);
								if(match.hasMatch())
									{	diskData		data;
										data.devName=match.captured(1).trimmed();
										data.mountPoint=match.captured(2).trimmed();
										data.label=QFileInfo(data.mountPoint).fileName();
										if(line.contains("nfs4"))
											data.fsType="NFS";
										if(line.contains("fuse.sshfs"))
											data.fsType="SSHFS";
										data.mounted=true;
										data.isValid=true;
										data.btn=NULL;
										this->diskList[data.devName]=data;
										//qDebug()<<match.captured(1).trimmed();
										//qDebug()<<match.captured(2).trimmed();
									}
	        				}
				}
			inputFile.close();
		}
}