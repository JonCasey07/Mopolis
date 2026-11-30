// Fill out your copyright notice in the Description page of Project Settings.


#include "DeckButtonClass.h"
#include "Components/TextBlock.h"
#include "DeckBuilderClass.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/GameModeBase.h"

void UDeckButtonClass::SetDeckData(const FDeck& Deck)
{
	DeckID = Deck.ID;
	
	if (DeckIDText)
	{
		DeckIDText->SetText(FText::AsNumber(DeckID));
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

	DeckBuilder->SetDeckID(DeckID);
	DeckBuilder->bAreEditingDeck = true;

	if (AGameModeBase* GameMode = UGameplayStatics::GetGameMode(this))
	{
		if (UFunction* Func = GameMode->FindFunction(FName("SwitchToDeckBuilder")))
		{
			GameMode->ProcessEvent(Func, nullptr);
		}
	}
}
