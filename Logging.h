#pragma once
#include <string_view>
#include <fstream>

std::string_view LOGFILE = "PackfileLimitAdjusterRDR2.log";

void Logging(std::string msg);
void ClearLog();
void FatalErrorExit();