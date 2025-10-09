// Copyright Epic Games, Inc. All Rights Reserved.

#include "SlateDemoUIModule/Public/SlateDemoUIModuleCommands.h"

#define LOCTEXT_NAMESPACE "FSlateDemoUIModuleModule"

void FSlateDemoUIModuleCommands::RegisterCommands()
{
	UI_COMMAND(OpenMainWindow, "SlateDemoUIModule", "Bring up SlateDemoUIModule window", EUserInterfaceActionType::Button, FInputChord());
}

#undef LOCTEXT_NAMESPACE
