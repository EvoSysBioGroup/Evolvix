
Before releasing the library:

1) You need to manually move the header files to the proper evolvix location
every time ANTLR generates them here.

They should go to




2) remove the absolute grammer paths from the generated sources: search for 
the grammar name 

	eLanguage.g

to find something like this

	/Users/LL/LLRepositories/Evolvix/Source/Parser/Sources/ANTLR/eLanguage.g