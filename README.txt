The submission ZIP constains all header and source files. The files include:
	main.cpp, Cache.hpp/cpp, CacheSet.hpp/cpp, CacheBlock.hpp/cpp, Config.hpp/cpp, TraceReader.hpp/cpp, CacheSimulator.hpp/cpp.
The project was made with CMake with a GCC_MinGW compiler on Windows in C++. The executable is named "simulate". 

In order to simulate the project:
1) Place all source and header files in one directory (including the CMakeLists.txt). 
2) Preferably in VS Code, the project can be compilied (build directory created) and run.
	* Ensure the input file are in the same location as where the project is being run from (likely the /build folder). This means the trace (input) files will need to be imported into the /build folder if running this way. Running from /build is not a requirment, and is a decision by the user.
3) There are two ways to execute the code:
	1) Once compiled (simulate.exe created), the project can be run from the CLI (./simulate <tracefile_argument>) with a trace file argument. This method is NO preferred.
	2) Once complied, execute the project (either in VS code or CLI or double-click the simulate.exe) and run without any arguments. The program will then prompt the user for the name of the trace file. Pressing "Enter" without providing a trace file will load the test.trace as a default. This is the preferred loading method.
	* If the user is advanced, the may run from the /build folder and specify the location of the file using ../test.trace. However, for most users, the above methods are simpiler.

Example Using Terminal in Project Directory without arguments (not preferred method):
	(base) PS C:\Users\gunde\ECE3504_P3> ./build/simulate.exe
	Enter trace file name (press Enter for default: test.trace):
	Using default trace file: test.trace
	Simulation complete. Results written to test.result
Here, the project is run from /ECE3504_P3. This means the trace files MUST be in /ECE3504_P3 and NOT in /build.

Example Using Terminal in Build Directory without arguments (not preferred method):
	(base) PS C:\Users\gunde\ECE3504_P3\build> simulate.exe
	Enter trace file name (press Enter for default: test.trace):
	Using default trace file: test.trace
	Simulation complete. Results written to test.result
Here, the project is run from /build. This means the trace files MUST be in /build.

Example Using Terminal in Build Direcotry with arguments (not preferred method):
	(base) PS C:\Users\gunde\ECE3504_P3\build> simulate.exe test.trace
	Simulation complete. Results written to test.result
Here, the project is run from /build. This means the trace files MUST be in /build.
