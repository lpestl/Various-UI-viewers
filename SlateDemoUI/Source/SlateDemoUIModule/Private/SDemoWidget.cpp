#include "SlateDemoUIModule/Public/SDemoWidget.h"

#include "Widgets/SBoxPanel.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Images/SImage.h"
#include "Styling/SlateTypes.h"
#include "Framework/Application/SlateApplication.h"

void SDemoWidget::Construct(const FArguments& InArgs)
{
	PanelLabels = InArgs._PanelLabels;

	// Root - Vertical Box
	ChildSlot
	[
		SNew(SVerticalBox)
		// VerticalBox Item
		+ SVerticalBox::Slot()
		.AutoHeight()
		.Padding(2)
		[
			// If panels is empty - show tooltip
			PanelLabels.Num() == 0
			? SNew(SVerticalBox)
				+SVerticalBox::Slot()
				[
					SNew(STextBlock).Text(FText::FromString(TEXT("No panels defined.")))
				]
			: SNew(SVerticalBox) // VerticalBox for dynamic adding panels
		]
	];

	TSharedPtr<SVerticalBox> RootVBox = StaticCastSharedRef<SVerticalBox>(ChildSlot.GetWidget());

	if (PanelLabels.Num() == 0)
	{
		return;
	}

	RootVBox->ClearChildren();

	for (int32 Index = 0; Index < PanelLabels.Num(); ++Index)
	{
		const FText& HeaderText = PanelLabels[Index];

		RootVBox->AddSlot()
		.AutoHeight()
		.Padding(4)
		[
			// "GroupPanel" implemented by Birder with style
			SNew(SBorder)
			.Padding(6)
			.BorderImage(FCoreStyle::Get().GetBrush("ToolPanel.GroupBorder"))
			[
				SNew(SVerticalBox)

				// Panel label
				+ SVerticalBox::Slot()
				.AutoHeight()
				.Padding(2, 0, 2, 6)
				[
					SNew(STextBlock)
					.Text(HeaderText)
					.Font(FCoreStyle::Get().GetFontStyle("EmbossedText"))
				]

				// Panels content: HorizontalBox
				+ SVerticalBox::Slot()
				.AutoHeight()
				[
					SNew(SHorizontalBox)

					+ SHorizontalBox::Slot()
					.VAlign(VAlign_Center)
					.FillWidth(1.0f)
					.Padding(2)
					[
						SNew(STextBlock)
						.Text(FText::Format(FText::FromString("Content for: {0}"), HeaderText))
						.AutoWrapText(true)
					]

					+ SHorizontalBox::Slot()
					.AutoWidth()
					.VAlign(VAlign_Center)
					.Padding(2)
					[
						SNew(SButton)
						.Text(FText::FromString("Press"))
						.OnClicked_Lambda([this, Index]() -> FReply
						{
							return this->OnButtonClicked_Internal(Index);
						})
					]
				]
			]
		];
	}
}

FReply SDemoWidget::OnButtonClicked_Internal(int32 PanelIndex)
{
	UE_LOG(LogTemp, Log, TEXT("Panel button clicked: %d"), PanelIndex);

	if (PanelButtonClickedCallback)
	{
		PanelButtonClickedCallback(PanelIndex);
	}

	return FReply::Handled();
}