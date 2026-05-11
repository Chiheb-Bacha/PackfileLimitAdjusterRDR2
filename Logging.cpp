#include "pch.h"

void Logging(std::string msg)
{
	std::ofstream myfile;
	myfile.open("PackfileLimitAdjusterRDR2.log", std::ios::app);
	myfile << msg << "\n\n";
	myfile.close();
}

void ClearLog()
{
	std::ofstream myfile;
	myfile.open("PackfileLimitAdjusterRDR2.log");
	myfile << "";
	myfile.close();
}