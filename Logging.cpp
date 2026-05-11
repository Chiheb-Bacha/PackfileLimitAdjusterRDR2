#include "pch.h"

void Logging(std::string msg) {
	std::ofstream myfile;
	myfile.open("PackfileLimitAdjusterRDR2.log", std::ios::app);
	myfile << msg << "\n";
	myfile.close();
}

void ClearLog()
{
	std::ofstream myfile;
	myfile.open("PackfileLimitAdjusterRDR2.log");
	myfile << "";
	myfile.close();
}

void FatalErrorExit() {

	Logging("FATAL ERROR, EXITING...");

	MessageBoxA(
		nullptr,
		"FATAL ERROR.\nCheck the Log for details.",
		"Packfile Limit Adjuster RDR2",
		MB_OK | MB_ICONERROR
	);

	TerminateProcess(GetCurrentProcess(), 0);
}