# DO NOT EDIT
# This makefile makes sure all linkable targets are
# up-to-date with anything they link to
default:
	echo "Do not invoke directly"

# For each target create a dummy rule so the target does not have to exist
/Users/Kurt/Documents/Repositories/Evolvix-working/Source/Libraries/Analyzers/SSA/SSA_SDM/Test/CMake_Output/Xcode/SDM\ Library\ Build/Debug/libSorting_Direct_Method.a:
/Users/Kurt/Documents/Repositories/Evolvix-working/Source/Libraries/Analyzers/SSA/SSA_SDM/Test/CMake_Output/Xcode/SDM\ Library\ Build/MinSizeRel/libSorting_Direct_Method.a:
/Users/Kurt/Documents/Repositories/Evolvix-working/Source/Libraries/Analyzers/SSA/SSA_SDM/Test/CMake_Output/Xcode/SDM\ Library\ Build/RelWithDebInfo/libSorting_Direct_Method.a:
/Users/Kurt/Documents/Repositories/Evolvix-working/Source/Libraries/Analyzers/SSA/SSA_SDM/Test/CMake_Output/Xcode/SDM\ Library\ Build/Release/libSorting_Direct_Method.a:


# Rules to remove targets that are older than anything to which they
# link.  This forces Xcode to relink the targets from scratch.  It
# does not seem to check these dependencies itself.
PostBuild.TestMain.Debug:
PostBuild.Sorting_Direct_Method.Debug: /Users/Kurt/Documents/Repositories/Evolvix-working/Source/Libraries/Analyzers/SSA/SSA_SDM/Test/CMake_Output/Xcode/Debug/TestMain
/Users/Kurt/Documents/Repositories/Evolvix-working/Source/Libraries/Analyzers/SSA/SSA_SDM/Test/CMake_Output/Xcode/Debug/TestMain:\
	/Users/Kurt/Documents/Repositories/Evolvix-working/Source/Libraries/Analyzers/SSA/SSA_SDM/Test/CMake_Output/Xcode/SDM\ Library\ Build/Debug/libSorting_Direct_Method.a
	/bin/rm -f /Users/Kurt/Documents/Repositories/Evolvix-working/Source/Libraries/Analyzers/SSA/SSA_SDM/Test/CMake_Output/Xcode/Debug/TestMain


PostBuild.Sorting_Direct_Method.Debug:
PostBuild.TestMain.Release:
PostBuild.Sorting_Direct_Method.Release: /Users/Kurt/Documents/Repositories/Evolvix-working/Source/Libraries/Analyzers/SSA/SSA_SDM/Test/CMake_Output/Xcode/Release/TestMain
/Users/Kurt/Documents/Repositories/Evolvix-working/Source/Libraries/Analyzers/SSA/SSA_SDM/Test/CMake_Output/Xcode/Release/TestMain:\
	/Users/Kurt/Documents/Repositories/Evolvix-working/Source/Libraries/Analyzers/SSA/SSA_SDM/Test/CMake_Output/Xcode/SDM\ Library\ Build/Release/libSorting_Direct_Method.a
	/bin/rm -f /Users/Kurt/Documents/Repositories/Evolvix-working/Source/Libraries/Analyzers/SSA/SSA_SDM/Test/CMake_Output/Xcode/Release/TestMain


PostBuild.Sorting_Direct_Method.Release:
PostBuild.TestMain.MinSizeRel:
PostBuild.Sorting_Direct_Method.MinSizeRel: /Users/Kurt/Documents/Repositories/Evolvix-working/Source/Libraries/Analyzers/SSA/SSA_SDM/Test/CMake_Output/Xcode/MinSizeRel/TestMain
/Users/Kurt/Documents/Repositories/Evolvix-working/Source/Libraries/Analyzers/SSA/SSA_SDM/Test/CMake_Output/Xcode/MinSizeRel/TestMain:\
	/Users/Kurt/Documents/Repositories/Evolvix-working/Source/Libraries/Analyzers/SSA/SSA_SDM/Test/CMake_Output/Xcode/SDM\ Library\ Build/MinSizeRel/libSorting_Direct_Method.a
	/bin/rm -f /Users/Kurt/Documents/Repositories/Evolvix-working/Source/Libraries/Analyzers/SSA/SSA_SDM/Test/CMake_Output/Xcode/MinSizeRel/TestMain


PostBuild.Sorting_Direct_Method.MinSizeRel:
PostBuild.TestMain.RelWithDebInfo:
PostBuild.Sorting_Direct_Method.RelWithDebInfo: /Users/Kurt/Documents/Repositories/Evolvix-working/Source/Libraries/Analyzers/SSA/SSA_SDM/Test/CMake_Output/Xcode/RelWithDebInfo/TestMain
/Users/Kurt/Documents/Repositories/Evolvix-working/Source/Libraries/Analyzers/SSA/SSA_SDM/Test/CMake_Output/Xcode/RelWithDebInfo/TestMain:\
	/Users/Kurt/Documents/Repositories/Evolvix-working/Source/Libraries/Analyzers/SSA/SSA_SDM/Test/CMake_Output/Xcode/SDM\ Library\ Build/RelWithDebInfo/libSorting_Direct_Method.a
	/bin/rm -f /Users/Kurt/Documents/Repositories/Evolvix-working/Source/Libraries/Analyzers/SSA/SSA_SDM/Test/CMake_Output/Xcode/RelWithDebInfo/TestMain


PostBuild.Sorting_Direct_Method.RelWithDebInfo:
