#pragma once

#include "Widgets/SCompoundWidget.h"
#include "Widgets/DeclarativeSyntaxSupport.h"
#include "Widgets/Views/SListView.h"
#include "CoreMinimal.h"

/**
 * SDemoWidget
 */
class SDemoWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SDemoWidget)
		: _PanelLabels()
	{}
		/** Labels for each group panels */
		SLATE_ARGUMENT(TArray<FText>, PanelLabels)

	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

private:
	/** Button click Handler */
	FReply OnButtonClicked_Internal(int32 PanelIndex);

private:
	/** Data */
	TArray<FText> PanelLabels;
	TFunction<void(int32)> PanelButtonClickedCallback;
};