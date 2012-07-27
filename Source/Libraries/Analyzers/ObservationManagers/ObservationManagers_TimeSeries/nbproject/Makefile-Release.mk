#
# Generated Makefile - do not edit!
#
# Edit the Makefile in the project folder instead (../Makefile). Each target
# has a -pre and a -post target defined where you can add customized code.
#
# This makefile implements configuration specific macros and targets.


# Environment
MKDIR=mkdir
CP=cp
GREP=grep
NM=nm
CCADMIN=CCadmin
RANLIB=ranlib
CC=gcc.exe
CCC=g++.exe
CXX=g++.exe
FC=g77.exe
AS=as.exe

# Macros
CND_PLATFORM=Cygwin-Windows
CND_CONF=Release
CND_DISTDIR=dist
CND_BUILDDIR=build

# Include project Makefile
include Makefile

# Object Directory
OBJECTDIR=${CND_BUILDDIR}/${CND_CONF}/${CND_PLATFORM}

# Object Files
OBJECTFILES= \
	${OBJECTDIR}/_ext/1978657732/TimeSeriesReporter.o \
	${OBJECTDIR}/main.o \
	${OBJECTDIR}/_ext/1978657732/TimeSeriesObserver.o \
	${OBJECTDIR}/_ext/1978657732/Cvodex.o


# C Compiler Flags
CFLAGS=

# CC Compiler Flags
CCFLAGS=
CXXFLAGS=

# Fortran Compiler Flags
FFLAGS=

# Assembler Flags
ASFLAGS=

# Link Libraries and Options
LDLIBSOPTIONS=

# Build Targets
.build-conf: ${BUILD_SUBPROJECTS}
	"${MAKE}"  -f nbproject/Makefile-${CND_CONF}.mk ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/observationmanagers_timeseries.exe

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/observationmanagers_timeseries.exe: ${OBJECTFILES}
	${MKDIR} -p ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}
	${LINK.cc} -o ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/observationmanagers_timeseries ${OBJECTFILES} ${LDLIBSOPTIONS} 

${OBJECTDIR}/_ext/1978657732/TimeSeriesReporter.o: /cygdrive/C/Users/Owner/Documents/NetBeansProjects/TS/TimeSeriesReporter.cpp 
	${MKDIR} -p ${OBJECTDIR}/_ext/1978657732
	${RM} $@.d
	$(COMPILE.cc) -O2 -MMD -MP -MF $@.d -o ${OBJECTDIR}/_ext/1978657732/TimeSeriesReporter.o /cygdrive/C/Users/Owner/Documents/NetBeansProjects/TS/TimeSeriesReporter.cpp

${OBJECTDIR}/main.o: main.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -O2 -MMD -MP -MF $@.d -o ${OBJECTDIR}/main.o main.cpp

${OBJECTDIR}/_ext/1978657732/TimeSeriesObserver.o: /cygdrive/C/Users/Owner/Documents/NetBeansProjects/TS/TimeSeriesObserver.cpp 
	${MKDIR} -p ${OBJECTDIR}/_ext/1978657732
	${RM} $@.d
	$(COMPILE.cc) -O2 -MMD -MP -MF $@.d -o ${OBJECTDIR}/_ext/1978657732/TimeSeriesObserver.o /cygdrive/C/Users/Owner/Documents/NetBeansProjects/TS/TimeSeriesObserver.cpp

${OBJECTDIR}/_ext/1978657732/Cvodex.o: /cygdrive/C/Users/Owner/Documents/NetBeansProjects/TS/Cvodex.cpp 
	${MKDIR} -p ${OBJECTDIR}/_ext/1978657732
	${RM} $@.d
	$(COMPILE.cc) -O2 -MMD -MP -MF $@.d -o ${OBJECTDIR}/_ext/1978657732/Cvodex.o /cygdrive/C/Users/Owner/Documents/NetBeansProjects/TS/Cvodex.cpp

# Subprojects
.build-subprojects:

# Clean Targets
.clean-conf: ${CLEAN_SUBPROJECTS}
	${RM} -r ${CND_BUILDDIR}/${CND_CONF}
	${RM} ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/observationmanagers_timeseries.exe

# Subprojects
.clean-subprojects:

# Enable dependency checking
.dep.inc: .depcheck-impl

include .dep.inc
