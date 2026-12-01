// Fill out your copyright notice in the Description page of Project Settings.


#include "DeckListClass.h"
#include "MopolisGameInstance.h"
#include "DeckButtonClass.h"
#include "Components/UniformGridPanel.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Blueprint/WidgetTree.h"

void UDeckListClass::AssignDeckBuilder(UDeckBuilderClass* InDeckBuilder)
{
	if (!DeckGrid)
	{
		return;
	}

	for (int32 Index = 0; Index < DeckGrid->GetChildrenCount(); ++Index)
	{
		if (UDeckButtonClass* DeckWidget = Cast<UDeckButtonClass>(DeckGrid->GetChildAt(Index)))
		{
			DeckWidget->SetDeckBuilderReference(InDeckBuilder);
		}
	}
}

void UDeckListClass::PopulateDeckList()
{
	const UMopolisGameInstance* GameInstance = Cast<UMopolisGameInstance>(GetGameInstance());

	if (!DeckGrid || !DeckButton || !GameInstance)
	{
		return;
	}
	
	DeckGrid->ClearChildren();
	if (ClearDecksButton)
	{
		ClearDecksButton->SetIsEnabled(true);
	}
	
	const TArray<FDeck>& Decks = GameInstance->GlobalDeckList.Decks;

	int32 CurRow = 0;
	for (auto Deck : Decks)
	{
		UDeckButtonClass* DeckWidget = CreateWidget<UDeckButtonClass>(this, DeckButton);
		if (!DeckWidget)
		{
			continue;
		}
		DeckWidget->SetDeckData(Deck);
		DeckGrid->AddChildToUniformGrid(DeckWidget, CurRow, 0);
		CurRow++;
	}
	
	if (Decks.IsEmpty())
	{
		if (ClearDecksButton)
		{
			ClearDecksButton->SetIsEnabled(false);
		}
		if (UTextBlock* NoDecksText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass()))
		{
			NoDecksText->SetFontSize(48);
			NoDecksText->SetText(FText::FromString(TEXT("Add a deck to get started!!")));
			DeckGrid->AddChildToUniformGrid(NoDecksText, 0, 0);
		}
	}
}

void UDeckListClass::ClearAllDecks()
{
	if (UMopolisGameInstance* GameInstance = Cast<UMopolisGameInstance>(GetGameInstance()))
	{
		GameInstance->GlobalDeckList.Decks.Empty();
		GameInstance->SaveData();
	}
	PopulateDeckList();
}
