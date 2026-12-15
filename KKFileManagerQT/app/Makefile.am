
AUTOMAKE_OPTIONS = subdir-objects
include ../flagsandlibs
include ../sources

kkfilemanagerqt_SOURCES = $(COMMONSRC)

pixfilesdir = $(pkgdatadir)/pixmaps
pixfiles_DATA = ../resources/pixmaps/*

scriptfilesdir = $(pkgdatadir)/scripts
scriptfiles_SCRIPTS = ../resources/scripts/README

bin_PROGRAMS = kkfilemanagerqt

man1_MANS = ../resources/man/kkfilemanagerqt.1

install-exec-hook:
	install -D ../resources/pixmaps/KKFileManagerQT.png $(DESTDIR)${prefix}/share/pixmaps/KKFileManagerQT.png
	install -D ../resources/pixmaps/KKFileManagerQT.desktop $(DESTDIR)${prefix}/share/applications/KKFileManagerQT.desktop
	cp -r "../resources/icons" "$(DESTDIR)$(pkgdatadir)"

uninstall-hook:
	rm -f $(DESTDIR)${prefix}/share/applications/KKFileManagerQT.desktop
	rm -f $(DESTDIR)${prefix}/share/pixmaps/KKFileManagerQT.png
	rm -fr $(pkgdatadir)

