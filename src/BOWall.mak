# ---------------------------------------------------------------------------
VERSION = BCB.01
# ---------------------------------------------------------------------------
!ifndef BCB
BCB = $(MAKEDIR)\..
!endif
# ---------------------------------------------------------------------------
PROJECT = BOWall.exe
OBJFILES = BOWall.obj Main.obj pehead.obj list.obj Vulnerable.obj about.obj \
   DLLPatch.obj
RESFILES = BOWall.res
RESDEPEN = $(RESFILES) Main.dfm about.dfm
LIBFILES = 
DEFFILE = 
# ---------------------------------------------------------------------------
CFLAG1 = -O2 -Hc -w -k- -r -vi -c -a4 -b- -w-par -w-inl -Vx -Ve -x
CFLAG2 = -Ic:\delphi\rx\units;$(BCB)\bin;$(BCB)\include;$(BCB)\include\vcl \
   -H=$(BCB)\lib\vcl.csm 
PFLAGS = -AWinTypes=Windows;WinProcs=Windows;DbiTypes=BDE;DbiProcs=BDE;DbiErrs=BDE \
   -Uc:\delphi\rx\units;$(BCB)\bin;$(BCB)\lib\obj;$(BCB)\lib \
   -Ic:\delphi\rx\units;$(BCB)\bin;$(BCB)\include;$(BCB)\include\vcl -$L- -$D- \
   -JPHNV -M     
RFLAGS = -ic:\delphi\rx\units;$(BCB)\bin;$(BCB)\include;$(BCB)\include\vcl 
LFLAGS = -Lc:\delphi\rx\units;$(BCB)\bin;$(BCB)\lib\obj;$(BCB)\lib -aa -Tpe -x \
   -V4.0 
IFLAGS = 
LINKER = tlink32
# ---------------------------------------------------------------------------
ALLOBJ = c0w32.obj $(OBJFILES)
ALLRES = $(RESFILES)
ALLLIB = $(LIBFILES) vcld.lib import32.lib cp32mt.lib 
# ---------------------------------------------------------------------------
.autodepend

$(PROJECT): $(OBJFILES) $(RESDEPEN) $(DEFFILE)
    $(BCB)\BIN\$(LINKER) @&&!
    $(LFLAGS) +
    $(ALLOBJ), +
    $(PROJECT),, +
    $(ALLLIB), +
    $(DEFFILE), +
    $(ALLRES) 
!

.pas.hpp:
    $(BCB)\BIN\dcc32 $(PFLAGS) { $** }

.pas.obj:
    $(BCB)\BIN\dcc32 $(PFLAGS) { $** }

.cpp.obj:
    $(BCB)\BIN\bcc32 $(CFLAG1) $(CFLAG2) -o$* $* 

.c.obj:
    $(BCB)\BIN\bcc32 $(CFLAG1) $(CFLAG2) -o$* $**

.rc.res:
    $(BCB)\BIN\brcc32 $(RFLAGS) $<
#-----------------------------------------------------------------------------
