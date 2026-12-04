// Fill out your copyright notice in the Description page of Project Settings.


#include "DeckListClass.h"
#include "MopolisGameInstance.h"
#include "DeckButtonClass.h"
#include "Components/UniformGridPanel.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Blueprint/WidgetTree.h"
#include "DesktopPlatformModule.h"
#include "IDesktopPlatform.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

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
	
	if (SaveDecksButton)
	{
		if (Decks.IsEmpty())
		{
			SaveDecksButton->SetIsEnabled(false);
		}
		else
		{
			SaveDecksButton->SetIsEnabled(true);
		}
	}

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

void UDeckListClass::SaveAllDecks()
{
	if (const UMopolisGameInstance* GameInstance = Cast<UMopolisGameInstance>(GetGameInstance()))
	{
		FDeckList SavedDeckList = GameInstance->GlobalDeckList;
		FString DeckListJsonString;
		if (FCardClass::SaveDeckListToJson(SavedDeckList, DeckListJsonString))
		{
			IDesktopPlatform* DesktopPlatform = FDesktopPlatformModule::Get();
			if (!DesktopPlatform)
			{
				UE_LOG(LogTemp, Error, TEXT("Cannot export decks: desktop platform support is unavailable."));
				return;
			}

			TArray<FString> SelectedFiles;
			const bool bSelectedFile = DesktopPlatform->SaveFileDialog(
				nullptr,
				TEXT("Export Decks"),
				FPaths::ProjectSavedDir(),
				FString::Printf(TEXT("AllCurrentDecks.json")),
				TEXT("JSON files (*.json)|*.json"),
				0,
				SelectedFiles);

			if (bSelectedFile && !SelectedFiles.IsEmpty() &&
				!FFileHelper::SaveStringToFile(DeckListJsonString, *SelectedFiles[0]))
			{
				UE_LOG(LogTemp, Error, TEXT("Failed to save decklist JSON to '%s'."), *SelectedFiles[0]);
			}
		}
	}
}

void UDeckListClass::LoadDeckList()
{
	if (UMopolisGameInstance* GameInstance = Cast<UMopolisGameInstance>(GetGameInstance()))
	{
		IDesktopPlatform* DesktopPlatform = FDesktopPlatformModule::Get();
		if (!DesktopPlatform)
		{
			UE_LOG(LogTemp, Error, TEXT("Cannot import decks: desktop platform support is unavailable."));
			return;
		}

		TArray<FString> SelectedFiles;
		const bool bSelectedFile = DesktopPlatform->OpenFileDialog(
			nullptr,
			TEXT("Import Decks"),
			FPaths::ProjectSavedDir(),
			TEXT(""),
			TEXT("JSON files (*.json)|*.json"),
			0,
			SelectedFiles);

		if (!bSelectedFile || SelectedFiles.IsEmpty())
		{
			return;
		}

		FString DeckListJson;
		if (!FFileHelper::LoadFileToString(DeckListJson, *SelectedFiles[0]))
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to read decklist JSON from '%s'."), *SelectedFiles[0]);
			return;
		}

		FDeckList LoadedDeckList;
		if (!FCardClass::LoadDeckListFromJson(DeckListJson, LoadedDeckList))
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to parse decklist JSON from '%s'."), *SelectedFiles[0]);
			return;
		}

		const int32 FirstAddedIndex = GameInstance->GlobalDeckList.Decks.Num();
		GameInstance->GlobalDeckList.Decks.Append(LoadedDeckList.Decks);

		for (int32 Index = FirstAddedIndex; Index < GameInstance->GlobalDeckList.Decks.Num(); ++Index)
		{
			GameInstance->GlobalDeckList.Decks[Index].ID = Index;
		}
		
		GameInstance->SaveData();
		PopulateDeckList();
	}
}
