// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Framework/Commands/Commands.h"
#include "SlateDemoUIModuleStyle.h"

class FSlateDemoUIModuleCommands : public TCommands<FSlateDemoUIModuleCommands>
{
public:

	FSlateDemoUIModuleCommands()
		: TCommands<FSlateDemoUIModuleCommands>(TEXT("SlateDemoUIModule"), NSLOCTEXT("Contexts", "SlateDemoUIModule", "SlateDemoUIModule application"), NAME_None, FSlateDemoUIModuleStyle::GetStyleSetName())
	{
	}

	// TCommands<> interface
	virtual void RegisterCommands() override;

public:
	TSharedPtr< FUICommandInfo > OpenMainWindow;
};