# Generated Makefile. При изменении этого файла вручную удалите данную строку

ifndef TARGET
TARGET = release
endif

ifndef SCENARIO
SCENARIO = $(wildcard *.feature)
endif

CPPLIST = $(wildcard *.cpp)
CSOURCES = $(wildcard *.c)
CPPSOURCES = $(filter-out %_unittest.cpp %_featuretest.cpp,$(CPPLIST))

TESTLIST = $(patsubst %.cpp,%,$(filter %_unittest.cpp,$(CPPLIST)))
TESTLISTEXE = $(patsubst %,$(TARGET)/%.exe,$(TESTLIST))
FEATURELISTEXE = $(patsubst %.cpp,$(TARGET)/%.exe,$(filter %_featuretest.cpp,$(CPPLIST)))

SMSOURCES = $(wildcard statemachine*.uxf)
SMGENERH = $(patsubst %.uxf,$(TARGET)/%.hpp,$(SMSOURCES))
SMGENERCPP = $(patsubst %.uxf,$(TARGET)/%.cpp,$(SMSOURCES))
SMGENER =  $(SMGENERH) $(SMGENERCPP)


CAIOSOURCES = $(wildcard *.caio)
CAIOGENERCPP = $(patsubst %.caio,$(TARGET)/%.cpp,$(CAIOSOURCES)) $(patsubst %.caio,$(TARGET)/%.lex.cpp,$(CAIOSOURCES)) $(patsubst %.caio,$(TARGET)/%.grm.cpp,$(CAIOSOURCES))
CAIOGENERH = $(patsubst %.caio,$(TARGET)/%.hpp,$(CAIOSOURCES))
CAIOGENER =  $(CAIOGENERH) $(CAIOGENERCPP)

LEXSOURCE = $(firstword $(wildcard *.lex))
GRMSOURCE = $(firstword $(wildcard *.grm))

ifneq (,$(LEXSOURCE))
LEXGENER = $(TARGET)/lex.yy.cpp
else
LEXGENER =
endif

CPPMLIST = $(wildcard *.cppm)
ifeq ($(CPPMLIST),)
MFLAGS =
SYSGCMLIST =
GCMLIST =
STDCPPM =
else
MFLAGS = -fmodules
SYSGCMLIST := $(shell importcppm.exe)
CPPMLIST := $(wildcard *.cppm)
GCMLIST = $(patsubst %.cppm,gcm.cache/%.gcm,$(CPPMLIST))
STDCPPM = std.cppm
endif

ifneq (,$(GRMSOURCE))
GRMGENER = $(TARGET)/y.tab.cpp
GRMHEADER = $(TARGET)/y.tab.hpp
else
GRMGENER =
GRMHEADER =
endif

CHEADERS = $(wildcard *.h)
CPPHEADERS = $(wildcard *.hpp)
ifeq ($(TARGET),coverage)
CCFLAGS = -O0  -fprofile-arcs -ftest-coverage
TESTLIBS = gmock gherkin-cpp units gcov
else ifeq ($(TARGET),debug)
CCFLAGS = -Wall -g -O0  
TESTLIBS = 
else
CCFLAGS = -Wall -O1  
TESTLIBS = 
endif
GCC = gcc -std=c23
GPP = g++ -std=c++23
LFLAGS = -Wl,--stack,83886080 -static
CPPLIBS =  stdc++exp conio2 nuklear bgi gdi32 msimg32 comdlg32 uuid oleaut32 ole32 reflex winmm
CLIBS =  conio2 nuklear gdi32 msimg32 winmm
ifneq (,$(strip $(CPPSOURCES) $(CPPMLIST) $(LEXSOURCE) $(GRMSOURCE) $(CAIOSOURCES) $(SMSOURCES)))
CC = $(GPP)
LIBS = $(CPPLIBS) $(TESTLIBS)
OBJS = $(sort $(patsubst %.c,$(TARGET)/%.o,$(CSOURCES)) $(patsubst %.cppm,$(TARGET)/%.o,$(CPPMLIST) $(STDCPPM)) $(patsubst %.cpp,$(TARGET)/%.o,$(subst $(TARGET)/,,$(CPPSOURCES) $(LEXGENER) $(GRMGENER) $(CAIOGENERCPP) $(SMGENERCPP))))
else
CC = $(GCC)
LIBS = $(CLIBS)
OBJS = $(sort $(patsubst %.c,$(TARGET)/%.o,$(CSOURCES)))
endif

CCCS = -finput-charset=utf-8 -fexec-charset=windows-1251
CCCW = -finput-charset=windows-1251 -fexec-charset=windows-1251
HS = $(sort $(CHEADERS) $(GRMHEADER) $(CAIOGENERH) $(SMGENERH))
INIT="C:\Users\DenisLike_User\Downloads\MinIDE\MinIDE\SciTE/../lib/initansicp.o"

ifeq ($(filter %.gcov, $(MAKECMDGOALS)),)
ifneq ($(wildcard $(TARGET)/*.gcda),)
CLEANGCDA:=$(shell del "$(TARGET)\\*.gcda")
endif
endif

.PHONY : all clean cleangcda featuretests unittests $(TESTLIST)

all: $(TARGET)/_all_.exe


cleangcda:

$(TARGET)/_all_.exe $(OBJS) $(GRMGENER) $(GRMHEADER) $(LEXGENER) $(CAIOGENER) $(SMGENER) $(TESTLIST) features: | $(TARGET)

$(TARGET):
	mkdir $(TARGET)

$(TARGET)/lex.yy.o: | $(LEXGENER)

$(TARGET)/y.tab.o: | $(GRMGENER)

$(LEXGENER): $(LEXSOURCE)
	reflex --flex -o$(LEXGENER) $<

$(GRMGENER) $(GRMHEADER): $(GRMSOURCE)
	bison -Werror=conflicts-sr,conflicts-rr -Wcounterexamples -o$(GRMGENER) -d $<


$(TARGET)/%.cpp $(TARGET)/%.hpp: %.uxf
	smgen -o $(TARGET)/ $<

$(TARGET)/%.cpp $(TARGET)/%.hpp $(TARGET)/%.lex.cpp $(TARGET)/%.grm.cpp: %.caio
	caio -o$(TARGET)/ $<
	ifexist.cmd $(TARGET)/$(patsubst %.caio,%.lex,$<) "reflex --flex -o$(TARGET)/$(patsubst %.caio,%.lex.cpp,$<) $(TARGET)/$(patsubst %.caio,%.lex,$<)" "echo // >$(TARGET)/$(patsubst %.caio,%.lex.cpp,$<)"
	ifexist.cmd $(TARGET)/$(patsubst %.caio,%.grm,$<) "bison -Werror=conflicts-sr,conflicts-rr -Wcounterexamples -o$(TARGET)/$(patsubst %.caio,%.grm.cpp,$<) $(TARGET)/$(patsubst %.caio,%.grm,$<)" "echo // >$(TARGET)/$(patsubst %.caio,%.grm.cpp,$<)"

$(TARGET)/%.o: %.cpp $(CPPHEADERS) $(HS)
	$(GPP) $(CCFLAGS) $(MFLAGS) $(if $(filter uc%,$<),$(CCCS),$(CCCW)) -o $@ -I. -I$(TARGET) -c $<

gcm.cache/std.gcm: std.cppm Makefile
	$(if $(wildcard $(TARGET)),,mkdir $(TARGET))
	$(if $(wordlist 1,10,$(SYSGCMLIST)),$(GPP) $(CCFLAGS) -c -fmodule-header=system -x c++-system-header $(wordlist 1,10,$(SYSGCMLIST)),)
	$(if $(wordlist 11,20,$(SYSGCMLIST)),$(GPP) $(CCFLAGS) -c -fmodule-header=system -x c++-system-header $(wordlist 11,20,$(SYSGCMLIST)),)
	$(if $(wordlist 21,30,$(SYSGCMLIST)),$(GPP) $(CCFLAGS) -c -fmodule-header=system -x c++-system-header $(wordlist 21,30,$(SYSGCMLIST)),)
	$(GPP) $(CCFLAGS) $(MFLAGS) $(CCCS) -o $(TARGET)/std.o -I. -I$(TARGET) -c $<

$(TARGET)/%.o gcm.cache/%.gcm: %.cppm $(CPPHEADERS) $(HS) gcm.cache/std.gcm
	$(GPP) $(CCFLAGS) $(MFLAGS) $(if $(filter uc%,$<),$(CCCS),$(CCCW)) -o $@ -I. -I$(TARGET) -c $<

$(TARGET)/%.o: $(TARGET)/%.cpp $(CPPHEADERS) $(HS)
	$(GPP) $(CCFLAGS) $(MFLAGS) $(if $(filter uc%,$<),$(CCCS),$(CCCW)) -o $@ -I. -I$(TARGET) -c $<

$(TARGET)/%.o: %.c $(HS)
	$(GCC) $(CCFLAGS) $(if $(filter uc%,$<),$(CCCS),$(CCCW)) -o $@ -I. -I$(TARGET) -c $<

$(TARGET)/_all_.exe: $(OBJS) Makefile
	$(CC) $(CCFLAGS) $(LFLAGS) -o $(TARGET)/_all_ $(OBJS) $(INIT) $(addprefix -l,$(LIBS))

$(TARGET)/%.exe: %.lex Makefile
	$(if $(wildcard $(TARGET)),,mkdir $(TARGET))
	reflex --flex --bison -o$(TARGET)/lex.yy.cpp $<
	$(GPP) $(CCFLAGS) $(LFLAGS) $(if $(filter uc%,$<),$(CCCS),$(CCCW)) -o $(TARGET)/$(patsubst %.lex,%,$<) -I. -I$(TARGET) $(TARGET)/lex.yy.cpp $(INIT) $(addprefix -l,$(CPPLIBS))

$(TARGET)/%.exe: %.grm Makefile
	$(if $(wildcard $(TARGET)),,mkdir $(TARGET))
	bison -Werror=conflicts-sr,conflicts-rr -Wcounterexamples -o$(TARGET)/y.tab.cpp $<
	$(GPP) $(CCFLAGS) $(LFLAGS) $(if $(filter uc%,$<),$(CCCS),$(CCCW)) -o $(TARGET)/$(patsubst %.grm,%,$<) -I. -I$(TARGET) $(TARGET)/y.tab.cpp $(INIT) $(addprefix -l,$(CPPLIBS))

$(TARGET)/%.exe: %.caio Makefile
	$(if $(wildcard $(TARGET)),,mkdir $(TARGET))
	caio.exe -o$(TARGET)/ $<
	ifexist.cmd $(TARGET)/$(patsubst %.caio,%.lex,$<) "reflex --flex -o$(TARGET)/$(patsubst %.caio,%.lex.cpp,$<) $(TARGET)/$(patsubst %.caio,%.lex,$<)" "echo // >$(TARGET)/$(patsubst %.caio,%.lex.cpp,$<)"
	ifexist.cmd $(TARGET)/$(patsubst %.caio,%.grm,$<) "bison -Werror=conflicts-sr,conflicts-rr -Wcounterexamples -o$(TARGET)/$(patsubst %.caio,%.grm.cpp,$<) $(TARGET)/$(patsubst %.caio,%.grm,$<)" "echo // >$(TARGET)/$(patsubst %.caio,%.grm.cpp,$<)"
	$(GPP) $(CCFLAGS) $(LFLAGS) -o $(TARGET)/$(patsubst %.caio,%,$<) $(TARGET)/$(patsubst %.caio,%.cpp,$<) $(TARGET)/$(patsubst %.caio,%.lex.cpp,$<) $(TARGET)/$(patsubst %.caio,%.grm.cpp,$<) $(INIT) $(addprefix -l,$(CPPLIBS))

$(TARGET)/%.exe: %.cpp2 Makefile
	$(if $(wildcard $(TARGET)),,mkdir $(TARGET))
	cpp2front.exe -p -o $(TARGET)/$(patsubst %.cpp2,%.cpp,$<) $<
	$(GPP) $(CCFLAGS) $(LFLAGS) $(if $(filter uc%,$<),$(CCCS),$(CCCW)) -o $(TARGET)/$(patsubst %.cpp2,%,$<) -I. -I$(TARGET) $(TARGET)/$(patsubst %.cpp2,%.cpp,$<) $(INIT) $(addprefix -l,$(CPPLIBS))

$(TARGET)/%.exe: %.c Makefile
	$(if $(wildcard $(TARGET)),,mkdir $(TARGET))
	$(GCC) $(CCFLAGS) $(LFLAGS) $(if $(filter uc%,$<),$(CCCS),$(CCCW)) -o $(TARGET)/$(patsubst %.c,%,$<) -I. -I$(TARGET) $< $(INIT) $(addprefix -l,$(CLIBS))

$(TARGET)/%.exe: %.cpp Makefile
	$(if $(wildcard $(TARGET)),,mkdir $(TARGET))
	$(GPP) $(CCFLAGS) $(LFLAGS) $(if $(filter uc%,$<),$(CCCS),$(CCCW)) -o $(TARGET)/$(patsubst %.cpp,%,$<) -I. -I$(TARGET) $< $(INIT) $(addprefix -l,$(CPPLIBS))

clean:
	$(if $(wildcard release),rmdir /q /s release)
	$(if $(wildcard debug),rmdir /q /s debug)
	$(if $(wildcard coverage),rmdir /q /s coverage)
	$(if $(wildcard temp),rmdir /q /s temp)
	$(if $(wildcard gcm.cache),rmdir /q /s gcm.cache)
	$(if $(wildcard *.orig),del *.orig)

$(TARGET)/%.c.gcov: %.c $(TARGET)/%.gcda
	gcov -b -s . -o $(TARGET) -m -r -f $< >$(TARGET)\\gcov.lst
	gcov2 $(TARGET)\\gcov.lst $@

$(TARGET)/%.cpp.gcov: %.cpp $(TARGET)/%.gcda
	gcov -b -s . -o $(TARGET) -m -r -f $< >$(TARGET)\\gcov.lst
	gcov2 $(TARGET)\\gcov.lst $@

$(TARGET)/libunits.a: $(OBJS) Makefile
	$(if $(wildcard $(TARGET)/libunits.a),del $(TARGET)\\libunits.a)
	ar -rv $(TARGET)/libunits.a $(OBJS)

featuretests: $(FEATURELISTEXE)
	set SCENARIO=$(SCENARIO) && runall.cmd $(subst /,\\,$^)

unittests: $(TESTLISTEXE)
	runall.cmd $(subst /,\\,$^)


$(TARGET)/%_unittest.exe: %_unittest.cpp $(TARGET)/libunits.a $(CPPHEADERS) $(CHEADERS)
	$(CC) $(CCFLAGS) $(LFLAGS) -L$(TARGET) -o $@  $< $(INIT) $(addprefix -l,$(LIBS))

$(TARGET)/%_featuretest.exe: %_featuretest.cpp $(TARGET)/libunits.a $(CPPHEADERS) $(CHEADERS)
	$(CC) $(CCFLAGS) $(LFLAGS) -L$(TARGET) -o $@  $< $(INIT) $(addprefix -l,$(LIBS))

