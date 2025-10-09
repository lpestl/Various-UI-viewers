// Copyright Epic Games, Inc. All Rights Reserved.

#include "SlateDemoUIApp.h"
#include "UnixCommonStartup.h"

int main(int argc, char *argv[])
{
	return CommonUnixMain(argc, argv, &RunSlateDemoUI);
}
