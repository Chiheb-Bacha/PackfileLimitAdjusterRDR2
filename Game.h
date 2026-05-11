#pragma once

#include <string>
#include <vector>

struct PatternPair
{
	std::string pattern;
	int offset;
};

void Initialize();
static void Patch();
void RelocateRelativePackFileArray(void* newPackFileArray, const std::vector<PatternPair>& list);
void AdjustPackFileArrayLimit();
static void SetStreamingInterface(char* si);
LPVOID FindPrevFreeRegion(LPVOID pAddress, LPVOID pMinAddr, DWORD dwAllocationGranularity);
void* AllocateStubMemory(size_t size);