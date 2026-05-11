#include "pch.h"
#include <cstdint>
#include <string_view>
#include "Game.h"
#include <fstream>
#include "Hooking.h"
#include "Logging.h"
#include <sstream>

uint32_t VanillaPackFileArray_Size;
uint32_t PackFileArray_Size;
void** newArray;
bool notFound = false;

static void(*g_origInitPackFileArray)(int);

static void InitPackFileArrayHook(int sizeFromConfig) 
{
	std::string msg = "Vanilla Max Packfile Count: " + std::to_string(sizeFromConfig) + "\n\n"
		+ "Max Packfile Count from the ini: " + std::to_string(PackFileArray_Size);
	Logging(msg);

	int newValue = PackFileArray_Size > sizeFromConfig ? PackFileArray_Size : sizeFromConfig;

	std::string msg1 = "Setting Max Packfile Count to: " + std::to_string(newValue);
	Logging(msg1);

	g_origInitPackFileArray(newValue);

	Logging("Packfile Limit Adjuster RDR2 - Success");
}

void Initialize() 
{
	ClearLog();
	Logging("Packfile Limit Adjuster RDR2 - Chiheb-Bacha");

	PackFileArray_Size = (uint32_t)GetPrivateProfileIntA("PACKFILE_SETTINGS", "PACKFILEARRAY_SIZE", 10000, ".\\PackfileLimitAdjusterRDR2.ini");

	Patch();

	if (notFound) {
		Logging("Packfile Limit Adjuster RDR2 - Failed");
	}
}

static void Patch()
{
	auto address = MemScanner::FindPatternBmh("e8 ? ? ? ? e8 ? ? ? ? e8 ? ? ? ? 33 d2 33 c9 e8 ? ? ? ? e8 ? ? ? ? 33 c9");
	if (!address) return;
	auto configCall = HookManager::SetCall((char*)address, InitPackFileArrayHook);
	g_origInitPackFileArray = configCall->fn;
}