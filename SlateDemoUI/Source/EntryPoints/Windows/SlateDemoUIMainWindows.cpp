// Copyright Epic Games, Inc. All Rights Reserved.


#include "SlateDemoUIApp.h"
#include "Windows/WindowsHWrapper.h"


/**
 * WinMain, called when the application is started
 */
int WINAPI WinMain( _In_ HINSTANCE hInInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR, _In_ int nCmdShow )
{
	// do the SlateDemoUI thing
	RunSlateDemoUI(GetCommandLineW());

	return 0;
}
