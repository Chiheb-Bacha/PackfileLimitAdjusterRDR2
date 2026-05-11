#include "pch.h"
#include <cstdint>
#include <string_view>
#include "Game.h"
#include <fstream>
#include "Hooking.h"
#include "Logging.h"
#include "GameVersion.h"
#include <sstream>

uint32_t VanillaPackFileArray_Size;
uint32_t PackFileArray_Size;
void** newArray;

static void(*g_origInitPackFileArray)(int);

static void InitPackFileArray(int sizeFromConfig) {
	std::string msg = "Vanilla Max Packfile Count: " + std::to_string(sizeFromConfig) + "\n"
		+ "Max Packfile Count from the ini: " + std::to_string(PackFileArray_Size) + "\n";
	Logging(msg);

	int newValue = PackFileArray_Size > sizeFromConfig ? PackFileArray_Size : sizeFromConfig;
	std::string msg1 = "Setting Max Packfile Count to: " + std::to_string(newValue) + "\n";

	g_origInitPackFileArray(newValue);

	Logging("Packfile Limit Adjuster RDR2 - Success\n");
}

void Initialize() 
{
	ClearLog();
	Logging("Packfile Limit Adjuster RDR2 - Chiheb-Bacha\n");

	PackFileArray_Size = (uint32_t)GetPrivateProfileIntA("PACKFILE_SETTINGS", "PACKFILEARRAY_SIZE", 10000, ".\\PackfileLimitAdjusterRDR2.ini");

	newArray = (void**)AllocateStubMemory(sizeof(void*) * PackFileArray_Size);
	memset(newArray, 0, sizeof(void*) * PackFileArray_Size);

	Patch();
	AdjustPackFileArrayLimit();

	if (MemScanner::notFound) FatalErrorExit();
}

static void Patch() {

	DWORD oldProtect;

	auto address = MemScanner::FindPatternBmh("e8 ? ? ? ? e8 ? ? ? ? e8 ? ? ? ? 33 d2 33 c9 e8 ? ? ? ? e8 ? ? ? ? 33 c9");
	if (!address) return;
	auto configCall = HookManager::SetCall((char*)address, InitPackFileArray);
	g_origInitPackFileArray = configCall->fn;
}

void AdjustPackFileArrayLimit()
{
	std::vector<PatternPair> patternPairs;

	patternPairs = {
		{ "48 8b 05 ? ? ? ? 48 8b 1c c8 48 85 db 74", 3 },
		{ "48 39 35 ? ? ? ? bd 01 00 00 00", 3 },
		{ "48 89 05 ? ? ? ? 7e", 3 },
		{ "48 8b 05 ? ? ? ? eb ? 40 88 6b 0a", 3 },
		{ "4c 8b 0d ? ? ? ? 0f b7 d1", 3 },
		{ "48 8b 05 ? ? ? ? 48 89 1c d0 eb", 3 },
		{ "48 8b 05 ? ? ? ? 48 39 34 f8", 3 },
		{ "48 8b 05 ? ? ? ? 48 89 1c f8", 3 },
		{ "48 8b 05 ? ? ? ? 48 89 08 48 8b c1", 3 },
		{ "48 8b 05 ? ? ? ? 48 83 24 d0 00", 3 },
		{ "48 8b 05 ? ? ? ? 48 89 3c c8 48 8d 05", 3 },
		{ "48 8b 05 ? ? ? ? 4a 83 24 c0 00 48 8d 05", 3 },
		{ "48 8b 05 ? ? ? ? 41 0f b7 d0 66 41 ff c0", 3 },
		{ "48 8b 0d ? ? ? ? e8 ? ? ? ? 48 8b 5c 24 ? 48 89 3d ? ? ? ? 48 83 c4 20", 3 },
		{ "48 8b 0d ? ? ? ? e8 ? ? ? ? 48 8b 5c 24 ? 48 89 3d ? ? ? ? 48 83 c4 20", 20 },
		{ "48 8b 05 ? ? ? ? 48 39 1c f8", 3 },
		{ "83 f9 ff 75 ? bb ff ff 00 00 eb ? 48 8b 0d", 15 },
		{ "48 8b 0d ? ? ? ? 8b c3 48 8d 54 24", 3 },
		{ "48 8b 05 ? ? ? ? 48 8b ca 83 64 24 ? 00", 3 },
		{ "83 fa ff 75 ? bb ff ff 00 00 eb ? 48 8b 0d", 15 },
		{ "48 8b 0d ? ? ? ? 8b c3 44 8b c7", 3 },
		{ "48 8b 05 ? ? ? ? 4c 8b 04 d0 4d 85 c0", 3 },
		{ "48 8b 05 ? ? ? ? 8b 52 ? 4e 8b 3c c0", 3 },
		{ "48 8b 05 ? ? ? ? 4c 8b 34 c8 4d 85 f6 0f 84 ? ? ? ? 8b 8c 24", 3 },
		{ "48 8b 05 ? ? ? ? 48 8b ce 48 c1 e9 10", 3 },
		{ "48 8b 05 ? ? ? ? 48 8b cf 48 c1 e9 10", 3 },
		{ "48 8b 0d ? ? ? ? 8b d0 48 c1 ea 10", 3 },
		{ "48 8b 05 ? ? ? ? 48 c1 ea 10", 3 },
		{ "48 8b 05 ? ? ? ? 48 8b f2 83 64 24 ? 00", 3 },
		{ "48 8b 05 ? ? ? ? 8b 56 14", 3 },
		{ "48 8b 05 ? ? ? ? 48 8b 0c c8 48 85 c9 74 ? 48 8b 01", 3 },
		{ "48 8b 05 ? ? ? ? 41 8b cd 48 c1 e9 10", 3 },
	};

	RelocateRelativePackFileArray(newArray, patternPairs);
}

LPVOID FindPrevFreeRegion(LPVOID pAddress, LPVOID pMinAddr, DWORD dwAllocationGranularity)
{
	ULONG_PTR tryAddr = (ULONG_PTR)pAddress;

	// Round down to the next allocation granularity.
	tryAddr -= tryAddr % dwAllocationGranularity;

	// Start from the previous allocation granularity multiply.
	tryAddr -= dwAllocationGranularity;

	while (tryAddr >= (ULONG_PTR)pMinAddr)
	{
		MEMORY_BASIC_INFORMATION mbi;
		if (VirtualQuery((LPVOID)tryAddr, &mbi, sizeof(MEMORY_BASIC_INFORMATION)) ==
			0)
			break;

		if (mbi.State == MEM_FREE)
			return (LPVOID)tryAddr;

		if ((ULONG_PTR)mbi.AllocationBase < dwAllocationGranularity)
			break;

		tryAddr = (ULONG_PTR)mbi.AllocationBase - dwAllocationGranularity;
	}

	return NULL;
}

void* AllocateStubMemory(size_t size)
{
	// Max range for seeking a memory block. (= 1024MB)
	const uint64_t MAX_MEMORY_RANGE = 0x40000000;

	void* origin = GetModuleHandle(NULL);

	ULONG_PTR minAddr;
	ULONG_PTR maxAddr;

	SYSTEM_INFO si;
	GetSystemInfo(&si);
	minAddr = (ULONG_PTR)si.lpMinimumApplicationAddress;
	maxAddr = (ULONG_PTR)si.lpMaximumApplicationAddress;

	if ((ULONG_PTR)origin > MAX_MEMORY_RANGE &&
		minAddr < (ULONG_PTR)origin - MAX_MEMORY_RANGE)
		minAddr = (ULONG_PTR)origin - MAX_MEMORY_RANGE;

	if (maxAddr > (ULONG_PTR)origin + MAX_MEMORY_RANGE)
		maxAddr = (ULONG_PTR)origin + MAX_MEMORY_RANGE;

	LPVOID pAlloc = origin;

	void* stub = nullptr;
	while ((ULONG_PTR)pAlloc >= minAddr)
	{
		pAlloc = FindPrevFreeRegion(pAlloc, (LPVOID)minAddr, si.dwAllocationGranularity);
		if (pAlloc == NULL)
			break;

		stub = VirtualAlloc(pAlloc, size, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
		if (stub != NULL)
			break;
	}

	return stub;
}

void RelocateRelativePackFileArray(void* newPackFileArray, const std::vector<PatternPair>& list)
{
	void* oldAddress = nullptr;

	for (auto& entry : list)
	{
		auto address = MemScanner::FindPatternBmh(entry.pattern);
		if (!address) continue;
		address += entry.offset;
		if (!oldAddress)
		{
			oldAddress = *(int32_t*)address + address + 4;
		}

		auto curTarget = *(int32_t*)address + address + 4;;
		assert(curTarget == oldAddress);

		DWORD oldProtect;
		VirtualProtect(address, sizeof(int32_t), PAGE_EXECUTE_READWRITE, &oldProtect);
		*(int32_t*)address = static_cast<int32_t>((intptr_t)newPackFileArray - (intptr_t)address - 4);
		VirtualProtect(address, sizeof(int32_t), oldProtect, &oldProtect);
	}
}