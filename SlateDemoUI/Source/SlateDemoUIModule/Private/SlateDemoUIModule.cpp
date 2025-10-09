// Copyright Epic Games, Inc. All Rights Reserved.

#include "SlateDemoUIModule/Public/SlateDemoUIModule.h"
#include "SlateDemoUIModule/Public/SlateDemoUIModuleStyle.h"
#include "SlateDemoUIModule/Public/SlateDemoUIModuleCommands.h"
#include "SlateDemoUIModule/Public/SDemoWidget.h"

#include "Widgets/Docking/SDockTab.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Text/STextBlock.h"

static const FName SlateDemoUIModuleTabName("SlateDemoUIModule");

#define LOCTEXT_NAMESPACE "FSlateDemoUIModule"

void FSlateDemoUIModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; 
	
	FSlateDemoUIModuleStyle::Initialize();
	FSlateDemoUIModuleStyle::ReloadTextures();

	FSlateDemoUIModuleCommands::Register();
	
	AppCommands = MakeShareable(new FUICommandList);

	AppCommands->MapAction(
		FSlateDemoUIModuleCommands::Get().OpenMainWindow,
		FExecuteAction::CreateRaw(this, &FSlateDemoUIModule::AppStarted),
		FCanExecuteAction());
		
	FGlobalTabmanager::Get()->RegisterNomadTabSpawner(SlateDemoUIModuleTabName, FOnSpawnTab::CreateRaw(this, &FSlateDemoUIModule::OnSpawnMainTab))
		.SetDisplayName(LOCTEXT("FSlateDemoUIModuleTabTitle", "Slate Demo UI"))
		.SetMenuType(ETabSpawnerMenuType::Hidden);
}

void FSlateDemoUIModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
	
	FSlateDemoUIModuleStyle::Shutdown();

	FSlateDemoUIModuleCommands::Unregister();

	FGlobalTabmanager::Get()->UnregisterNomadTabSpawner(SlateDemoUIModuleTabName);
}

TSharedRef<SDockTab> FSlateDemoUIModule::OnSpawnMainTab(const FSpawnTabArgs& SpawnTabArgs)
{
	TArray<FText> Labels;
	Labels.Add(FText::FromString("Panel A"));
	Labels.Add(FText::FromString("Panel B"));
	Labels.Add(FText::FromString("Panel C"));

	return SNew(SDockTab)
		.TabRole(ETabRole::NomadTab)
		[
			SNew(SDemoWidget)
			.PanelLabels(Labels)
		];
}

void FSlateDemoUIModule::AppStarted()
{
	FGlobalTabmanager::Get()->TryInvokeTab(SlateDemoUIModuleTabName);
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FSlateDemoUIModule, SlateDemoUIModule)