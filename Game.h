#pragma once

#include <string>

struct PatternPair
{
	std::string pattern;
	int offset;
};

void Initialize();
static void Patch();
extern bool notFound;