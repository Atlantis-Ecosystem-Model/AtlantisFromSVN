Building Atlantis using visual studio.net 2003

1. Edit the environment_variables.bat file.

	This bat file needs to be run to set your environment variables to include a path to all the .h file and .lib files.
	This means you only have to add one path to the visual studio c++ folders for the include and library files.
	
	The file will look like:
	
	@echo on
	setx ATLANTIS_INCLUDE C:\Atlantis\Atlantis_original\atlantis\atassess\include;C:\Atlantis\Atlantis_original\atlantis\atecology\include;C:\Atlantis\Atlantis_original\atlantis\ateconomic\include;C:\Atlantis\Atlantis_original\atlantis\atlantismain\include;C:\Atlantis\Atlantis_original\atlantis\atlantisUtil\include;C:\Atlantis\Atlantis_original\atlantis\atmanage\include;C:\Atlantis\sjwlib\include;C:\Atlantis\netcdf\include;C:\Atlantis\Atlantis_original\atlantis\atlantisUtil\treLib;C:\Atlantis\Atlantis_original\atlantis\atlantisTestSuite\Cunit; -m
	setx ATLANTIS_LIB C:\Atlantis\Atlantis_original\atlantis\atlib\atassess\Debug;C:\Atlantis\Atlantis_original\atlantis\atlib\atecology\Debug;C:\Atlantis\Atlantis_original\atlantis\atlib\ateconomic\Debug;C:\Atlantis\Atlantis_original\atlantis\atlib\atlantisUtil\Debug;C:\Atlantis\Atlantis_original\atlantis\atlib\atmanage\Debug;C:\Atlantis\Atlantis_original\atlantis\atlib\atphysics\Debug;C:\Atlantis\sjwlib\sjwlib\Debug;C:\Atlantis\netcdf\lib;C:\Atlantis\Atlantis_original\atlantis\atlantisUtil\treLib;C:\Atlantis\Atlantis_original\atlantis\atlib\atlantisTestSuite\Debug;C:\Atlantis\Atlantis_original\atlantis\atlantisTestSuite\Cunit -m
	
	@echo off


	You need to do a global find and replace the "C:\Atlantis\Atlantis_original\atlantis" part to whereever you have the atlantis code on your computer.
	
	DO NOT SAVE YOUR CHANGES TO THIS FILENAME - SAVE THE FILE AS SOMETHING ELSE.
	
	(otherwise when you check in your code changes you will overwrite the file in the CVS repository. When others then check out your changes their bat file
	will be overwritten)
	
	So save it to something unique like "bec_environment_variables.bat".
	
	Once you have done this open a windows command prompt and go to the directory where the bec_environment_variables.bat file is.
	
	(
		use "cd" to move to a folder for example "cd becs" would move to a folder called becs.
		
		see http://www.ss64.com/nt/ for more windows commands.
	)
	
	run the environment_variables.bat file by typing "bec_environment_variables.bat" 
	
	(
		you can just type "bec" and then use the tab key to find the correct file.
	)
	
	Once you have run this you can open visual studio.

	(
		Note if you need to change your environment variables you will need to restart studio. This application reads the environment variables
		once upon startup - so if you change then you need to restart for the changes to take effect
	)
		
2. Create folders for each of the libraries in atlantis.

	Go to the atlantis directory where you have installed the source code. Create a folder called atlib and then within this folder create the following folders:
		atlantis
		atassess
		atecology
		atecomonic
		atphyics
		atmanage
		atlantisUtil
		atlantisTestSuite
	
	
2. Create a new Blank Solution called atlantis. 

	Ensure that this is saved to atlantis\atlib\atlantis where atlantis is the directory that you have installed the atlantis code to. 


3. Tell studio where to find your header and lib files.

	"Tools->Options->Projects->VC++ Directories".
	
	Select the Libary files option from the "Show directories for" combo box. 
	
	Click the new folder button and type "$(ATLANTIS_LIB)". This is telling visual studio to look in the folders specified in the ATLANTIS_LIB environment 
	variable.
	
	Similarly add "$(ATLANTIS_INCLUDE)" to the Include files.
	
4. Create projects for each of the following libraries:
	atassess
	atecology
	ateconomic
	atmanage
	atphysics
	atlantisUtil

	To create a new project right click on your solution in the Solution Explorer and select Add->New Project from the context menu displayed.
	If you use the add new project option in the file menu ensure you add the new project to the existing solution not close solution. Its nice to end up 
	with one solution that contains all your atlantis projects.
	
	When you create a project for each of the libraries the project name should be the name of the library. For example for the atassess library 
	the project name should be atassess and the location should be atlantis\atlib\atassess. 
	
	The project type should be "Visual C++ Projects\Win32" and Win32 Console Project. 
	One the next screen click the "Application Settings" link and select "static library" and ensure the precompiled header tick box is not ticked.
	
	You need to add the .c and .h files to each project. For example add the existing files to atassess by right clicking on the project name and selecting 
	the add->Add existing items option. Browse to atlantis\atassess and select all of the .c files. Do the same for the .h files in the atlantis\atassess\include
	folder. You should then see the .c files in the project source folder and the .h files in the project include folder. Do teh same for each project (note atphysics does not have 
	any .h files).
	
5. Create the main atlantis application.

	Create a new project called "atlantismain" in "atlantis\atlib\atlantismain". Again this will be a Win32 Console Project but do not select 
	"Static Library" under the application settings panel - leave the "Console application" option selected and tick the "empty project" option.
	
	
	You then need to tell the atlantismain project to link to the .lib files created for the above projects.
	
	Right click on the "atlantismain" project and select the Properties option. Expand Configuration Properties and Linker. Select the Command Line option
	under linker.
	
	Copy and paste the following into the Additional Options box:
	
	netcdfs.lib sjwlib.lib tre.lib atlantisUtil.lib atphysics.lib atecology.lib atassess.lib atmanage.lib 
	ateconomic.lib /nologo /subsystem:console /incremental:yes /pdb:"Debug/atlantismain.pdb" /debug /machine:I386 
	/nodefaultlib:"libcmt.lib" /out:"Debug/atlantismain.exe" /pdbtype:sept 
	
	
6. Right - right click on the solution and select build all.


If there are linkage errors make sure that your environment variables are being set correctly. You may have an additional atlantis folder in the path.
(Remember if you change your environment_variables.bat you need to run it again, and then restart visual studio.
