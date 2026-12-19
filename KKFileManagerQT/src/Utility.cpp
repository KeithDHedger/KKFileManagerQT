/*
 *
 * ©K. D. Hedger. Sat 19 Dec 15:34:48 GMT 2026 keithdhedger@gmail.com

 * This file (Utility.cpp) is part of KKFileManagerQT.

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

#include "Utility.h"

UtilityClass::~UtilityClass()
{
}

UtilityClass::UtilityClass()
{
}

QString UtilityClass::titleCaseString(QString str)
{
	QStringList words;
	words=str.toLower().split(QLatin1Char(' '),Qt::SkipEmptyParts);
	for(QString &word:words)
		word[0]=word[0].toTitleCase();

	return(words.join(QLatin1Char(' ')));
}

void UtilityClass::connectCBByName(QStringView name,CC_Callback cb)
{
	this->cbByName[qHash(name)]=cb;
}

void UtilityClass::triggerCallbackByName(QStringView name,QString txt)
{
	if(this->cbByName.contains(qHash(name)))
		this->cbByName[qHash(name)](txt);
}

bool UtilityClass::eventFilter(QObject *watched,QEvent *event)
{
	if(event->type() == QEvent::DragEnter)
		{
			QDragEnterEvent *dragEvent=static_cast<QDragEnterEvent*>(event);
			if(dragEvent->mimeData()->hasUrls())
				{
					dragEvent->acceptProposedAction();
					return true;
				}
		}

	if(event->type()==QEvent::Drop)
		{
			QDropEvent *dropEvent=static_cast<QDropEvent*>(event);
			if(dropEvent->mimeData()->hasUrls())
				{
					const QList<QUrl> urls=dropEvent->mimeData()->urls();
					for(const QUrl &url : urls)
						this->triggerCallbackByName(QStringLiteral("droppedurl"),url.toString());

					dropEvent->acceptProposedAction();
					return true;
				}
		}

	return QObject::eventFilter(watched, event);
}

QPair<quint64,quint64> UtilityClass::countEntries(const QString &path)
{
	quint64 files=0;
	quint64 folders=0;

	if(QFileInfo(path).isFile()==true)
		files=1;

	QDir dir(path);
	const QFileInfoList entries=dir.entryInfoList(QDir::Files|QDir::Dirs|QDir::Hidden|QDir::System|QDir::NoDotAndDotDot,QDir::NoSort);

	for(const QFileInfo &entry : entries)
		{
			if(entry.isDir())
				{
					folders++;
					const auto subcounts=countEntries(entry.filePath());
					files+=subcounts.first;
					folders+=subcounts.second;
				}
			else
				{
					files++;
				}
		}

	return{files,folders};
}

bool UtilityClass::doCopyFile(QString src,QString dst)
{
	QFile input(src);

	if (!input.open(QIODevice::ReadOnly))
		{
			this->errors.append("Cannot read: " + src +"\n" + input.errorString());
			this->copiedBytes += QFileInfo(src).size();
			return true;
		}
	this->totalBytes=input.size();

	QFile output(dst);
	if (!output.open(QIODevice::WriteOnly))
		{
			this->errors.append("Cannot write: " + dst +"\n" + output.errorString());
			this->copiedBytes += QFileInfo(src).size();
			return true;
		}

	while(!input.atEnd())
		{
			QByteArray buffer = input.read(bufferSize);

			if(input.error() != QFileDevice::NoError)
				{
					this->errors.append("Read error: " + src);
					output.close();
					return(false);
				}

			if(!buffer.isEmpty())
				{
					if(output.write(buffer) != buffer.size())
						{
							this->errors.append("Write error: " + dst +"\n" + output.errorString());
							output.close();
							return(false);
						}
				}
		}
	return(true);
}


bool UtilityClass::copyLikeCpNoDereference(const QString &src, const QString &dst,QString *error)
{
	const QFileInfo info(src);

	this->totcnt++;
	fileProgress->setValue(totcnt);

	if (info.isSymLink())
		{
			// Unlike symLinkTarget(), readSymLink() preserves a relative link target.
			const QByteArray target = info.readSymLink().toLocal8Bit();
			const QByteArray linkPath = dst.toLocal8Bit();

			if (::symlink(target.constData(), linkPath.constData()) == 0)
				return true;

			if (error)
				*error = QString::fromLocal8Bit(std::strerror(errno));
			return false;
		}

	qApp->processEvents(QEventLoop::ExcludeUserInputEvents|QEventLoop::ExcludeSocketNotifiers);
usleep(1000);
	return(doCopyFile(src,dst));
}

bool UtilityClass::copyFolder(const QString &source, const QString &destination)
{
	QString path;
	QString relative;
	QString target;
	QFileInfo info;

	QDir sourceDir(source);
	if(!sourceDir.exists() || !QDir().mkpath(destination))
		return(false);

	QDirIterator it(source,QDir::AllEntries | QDir::NoDotAndDotDot,QDirIterator::Subdirectories);

	while(it.hasNext())
		{
			path=it.next();
			relative=sourceDir.relativeFilePath(path);
			target=QDir(destination).filePath(relative);
			info.setFile(path);

			if(info.isDir())
				{
					this->totcnt++;
					this->fileProgress->setValue(totcnt);

					if(!QDir().mkpath(target))
						{
						//qDebug()<<target<<"exists";
						//errors<<target<<"exists";
						//return(false);
						}
				}
			else if(info.isFile())
				{
					if (!QDir().mkpath(QFileInfo(target).absolutePath()) || !	copyLikeCpNoDereference(path, target))
					{
					//qDebug()<<QFileInfo(target).absolutePath()<<"exists";
					//errors<<QFileInfo(target).absolutePath()<<"exists";
						//return(false);
					}
				}
		}
	return(true);
}

void UtilityClass::copyFileDialog(QStringList src,QString dst)
{
	QVBoxLayout	*layout;
	QString		 dest;
	int			totalfanf=0;

	this->dialog=new QDialog;
	layout=new QVBoxLayout(this->dialog);

	this->fileProgress=new QProgressBar(this->dialog);
	this->fileProgress->setMinimum(1);
	this->fileProgress->setMaximum(100);
	this->fileProgress->setValue(1);

	layout->addWidget(new QLabel("Copied",this->dialog));
	layout->addWidget(this->fileProgress);

	this->dialog->setLayout(layout);
	this->dialog->show();

	for(const QString &str:src)
		{
			QPair[fileCount,folderCount]=this->countEntries(str);
			totalfanf+=fileCount+folderCount;
		}
	fileProgress->setMaximum(totalfanf);
	this->totcnt=0;

	for( const QString &str:src)
		{
			if(QFileInfo(str).isDir()==true)
				{
					dest=QString("%1/%2").arg(dst).arg(QFileInfo(str).fileName());
					this->copyFolder(str,dest);
				}
			else
				{
					if(QFileInfo(dst).isDir()==true)
						{
							dest=QString("%1/%2").arg(dst).arg(QFileInfo(str).fileName());
						}
					this->copyLikeCpNoDereference(str,dest);
				}
		}

	this->dialog->hide();
	delete this->dialog;
}