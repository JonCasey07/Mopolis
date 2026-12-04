// Fill out your copyright notice in the Description page of Project Settings.


#include "DeckButtonClass.h"
#include "Components/TextBlock.h"
#include "DeckBuilderClass.h"
#include "DeckListClass.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/GameModeBase.h"
#include "DesktopPlatformModule.h"
#include "IDesktopPlatform.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

void UDeckButtonClass::SetDeckData(const FDeck& Deck)
{
	CurDeckID = Deck.ID;
	
	if (DeckIDText)
	{
		DeckIDText->SetText(FText::AsNumber(CurDeckID));
	}
	
	if (DeckName)
	{
		DeckName->SetText(FText::FromString(Deck.Name));
	}
}

void UDeckButtonClass::SetDeckBuilderReference(UDeckBuilderClass* InDeckBuilder)
{
	DeckBuilder = InDeckBuilder;
}

void UDeckButtonClass::OnDeckButtonClick()
{
	if (!DeckBuilder)
	{
		UE_LOG(LogTemp, Warning, TEXT("Cannot open deck: no deck builder reference was set."));
		return;
	}

	DeckBuilder->SetDeckID(CurDeckID);
	DeckBuilder->bAreEditingDeck = true;

	if (AGameModeBase* GameMode = UGameplayStatics::GetGameMode(this))
	{
		if (UFunction* Func = GameMode->FindFunction(FName("SwitchToDeckBuilder")))
		{
			GameMode->ProcessEvent(Func, nullptr);
		}
	}
}

void UDeckButtonClass::OnDeleteButtonClick()
{
	if (UMopolisGameInstance* GameInstance = Cast<UMopolisGameInstance>(GetGameInstance()))
	{
		GameInstance->GlobalDeckList.Decks.RemoveAt(CurDeckID, EAllowShrinking::Yes);
		for (int32 i = CurDeckID; i < GameInstance->GlobalDeckList.Decks.Num(); i++)
		{
			GameInstance->GlobalDeckList.Decks[i].ID = i;
		}
		
	}
	
	if (UDeckListClass* DeckList = GetTypedOuter<UDeckListClass>())
	{
		DeckList->PopulateDeckList();
	}
}

void UDeckButtonClass::OnSaveButtonClick()
{
	if (const UMopolisGameInstance* GameInstance = Cast<UMopolisGameInstance>(GetGameInstance()))
	{
		if (!GameInstance->GlobalDeckList.Decks.IsValidIndex(CurDeckID))
		{
			UE_LOG(LogTemp, Warning, TEXT("Cannot export deck: invalid deck ID %d."), CurDeckID);
			return;
		}

		FDeckList SavedDeckAsList;
		SavedDeckAsList.Decks.Add(GameInstance->GlobalDeckList.Decks[CurDeckID]);
		
		FString DeckJsonString;
		if (FCardClass::SaveDeckListToJson(SavedDeckAsList, DeckJsonString))
		{
			IDesktopPlatform* DesktopPlatform = FDesktopPlatformModule::Get();
			if (!DesktopPlatform)
			{
				UE_LOG(LogTemp, Error, TEXT("Cannot export deck: desktop platform support is unavailable."));
				return;
			}

			TArray<FString> SelectedFiles;
			const bool bSelectedFile = DesktopPlatform->SaveFileDialog(
				nullptr,
				TEXT("Export Deck"),
				FPaths::ProjectSavedDir(),
				FString::Printf(TEXT("%s.json"), *SavedDeckAsList.Decks[0].Name),
				TEXT("JSON files (*.json)|*.json"),
				0,
				SelectedFiles);

			if (bSelectedFile && !SelectedFiles.IsEmpty() &&
				!FFileHelper::SaveStringToFile(DeckJsonString, *SelectedFiles[0]))
			{
				UE_LOG(LogTemp, Error, TEXT("Failed to save deck JSON to '%s'."), *SelectedFiles[0]);
			}
		}
	}
}
