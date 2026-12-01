// Fill out your copyright notice in the Description page of Project Settings.


#include "DeckBuilderClass.h"
#include "CardButtonClass.h"
#include "IContentBrowserSingleton.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Overlay.h"
#include "Components/EditableText.h"

void UDeckBuilderClass::InitializeDeck()
{
	const UMopolisGameInstance* GameInstance = Cast<UMopolisGameInstance>(GetGameInstance());
	
	if (bAreEditingDeck)
	{
		// if editing deck, CurDeck ID is initialized previously with the deck ID to edit
		int32 DeckIndex = CurDeck.ID;
		CurDeck = GameInstance->GlobalDeckList.Decks[DeckIndex];
		ChampionIndex = CurDeck.ChampionID;
		if (DeckNameInput)
		{
			DeckNameInput->SetText(FText::FromString(CurDeck.Name));
		}
		UpdatePostChampionWidget();
	}
	else
	{
		// if not editing a deck, everything is sent to blank and the ID is just the next deck slot
		CurDeck.NumCards = 0;
		CurDeck.CardFreqArray.Init(0, GameInstance->GlobalCardList.Cards.Num());
		CurDeck.ID = GameInstance->GlobalDeckList.Decks.Num();
		if (DeckNameInput)
		{
			DeckNameInput->SetText(FText::GetEmpty());
		}
		PopulateChampionGrid(6);
	}
}

void UDeckBuilderClass::PopulateChampionGrid(const int32 NumColumns)
{
	if (SaveButton && DeckNameInput)
	{
		SaveButton->SetIsEnabled(false);
	}
	if (EditButton)
	{
		EditButton->SetIsEnabled(false);
	}
	
	if (DeckNumCount)
	{
		DeckNumCount->SetText(FText::FromString(FString::Printf(TEXT("%d/%d"), 0, MaxCards)));
	}
	
	if (BuilderAdvice)
	{
		BuilderAdvice->SetFontSize(48);
		BuilderAdvice->SetText(FText::FromString(TEXT("Pick your Champion")));
	}
	
	if (ChampionDetails)
	{
		ChampionDetails->SetFontSize(24);
		ChampionDetails->SetText(FText::FromString(TEXT("Champion Name + Color")));
	}
	
	if (!CardGrid || !CardButton || NumColumns <= 0)
	{
		return;
	}

	CardGrid->ClearChildren();

	const UMopolisGameInstance* GameInstance =
		Cast<UMopolisGameInstance>(GetGameInstance());

	if (!GameInstance)
	{
		return;
	}

	const TArray<FCardData>& Cards = GameInstance->GlobalCardList.Cards;

	int32 CurRow = 0;
	int32 CurCol = 0;

	for (int32 i = 0; i < Cards.Num(); ++i)
	{
		// if card is not a champion, skip it
		if (!Cards[i].Class.Equals(Cards[0].Class))
		{
			continue;
		}

		UCardButtonClass* CardWidget = CreateWidget<UCardButtonClass>(this, CardButton);
		if (!CardWidget)
		{
			continue;
		}

		CardWidget->SetCardData(Cards[i]);
		CardGrid->AddChildToUniformGrid(CardWidget, CurRow, CurCol);
		++i;
		++CurCol;
		if (CurCol >= NumColumns)
		{
			CurCol = 0;
			++CurRow;
		}
	}
}

void UDeckBuilderClass::SetChampionIndex(const int32 InChampionIndex)
{
	ChampionIndex = InChampionIndex;
	UpdatePostChampionWidget();
}

void UDeckBuilderClass::SetChampion()
{
	if (const UMopolisGameInstance* GameInstance = Cast<UMopolisGameInstance>(GetGameInstance()))
	{
		Champion = GameInstance->GlobalCardList.Cards[ChampionIndex];
		ChampionBack = GameInstance->GlobalCardList.Cards[ChampionIndex + 1];
	}
}

void UDeckBuilderClass::UpdatePostChampionWidget()
{
	if (EditButton)
	{
		EditButton->SetIsEnabled(true);
	}
	if (SaveButton && !DeckNameInput->GetText().IsEmpty())
	{
		SaveButton->SetIsEnabled(true);
	}
	
	SetChampion();
	
	if (DeckNumCount)
	{
		DeckNumCount->SetText(FText::FromString(FString::Printf(TEXT("%d/%d"), CurDeck.NumCards, MaxCards)));
	}
	
	if (BuilderAdvice)
	{
		BuilderAdvice->SetFontSize(48);
		BuilderAdvice->SetText(FText::FromString(TEXT("Pick your remaining cards")));
	}
	
	if (ChampionDetails)
	{
		ChampionDetails->SetFontSize(24);
		if (Champion.Aspect.Equals(ChampionBack.Aspect))
		{
			ChampionDetails->SetText(FText::FromString(FString::Printf(TEXT("%s/%s \n%s"), *Champion.Name, *ChampionBack.Name, *Champion.Aspect)));
		}
		else
		{
			ChampionDetails->SetText(FText::FromString(FString::Printf(TEXT("%s/%s \n%s/%s"), *Champion.Name, *ChampionBack.Name, *Champion.Aspect, *ChampionBack.Aspect)));
		}
	}
	
	PopulateCardGrid(6);

}

void UDeckBuilderClass::UpdateDeckName(FString DeckName)
{
	CurDeck.Name = DeckName;
	if (SaveButton && !SaveButton->GetIsEnabled() && CurDeck.NumCards > 0)
	{
		SaveButton->SetIsEnabled(true);
	}
}

void UDeckBuilderClass::PopulateCardGrid(const int32 NumColumns)
{
	if (!CardGrid || !CardButton || NumColumns <= 0)
	{
		return;
	}

	CardGrid->ClearChildren();

	const UMopolisGameInstance* GameInstance =
		Cast<UMopolisGameInstance>(GetGameInstance());

	if (!GameInstance)
	{
		return;
	}

	const TArray<FCardData>& Cards = GameInstance->GlobalCardList.Cards;
	
	int32 CurRow = 0;
	int32 CurCol = 0;

	for (int32 i = 0; i < Cards.Num(); ++i)
	{
		if (Cards[i].Class.Equals(Champion.Class))
		{
			++i;
			continue;
		}
		if (!(Cards[i].Aspect.Equals(Champion.Aspect) || Cards[i].Aspect.Equals(ChampionBack.Aspect) 
			|| Cards[i].Aspect.Equals("Colorless(White)")))
		{
			continue;
		}
		
		

		UCardButtonClass* CardWidget = CreateWidget<UCardButtonClass>(this, CardButton);
		if (!CardWidget)
		{
			continue;
		}

		UE_LOG(LogTemp, Log, TEXT("%s logged"), *Cards[i].Name);
		CardWidget->SetCardData(Cards[i]);
		CardGrid->AddChildToUniformGrid(CardWidget, CurRow, CurCol);
		++CurCol;
		if (CurCol >= NumColumns)
		{
			CurCol = 0;
			++CurRow;
		}
	}
}

void UDeckBuilderClass::EditChampion()
{
	bAreEditingChampion = true;
	
	if (BuilderAdvice)
	{
		BuilderAdvice->SetFontSize(30);
		BuilderAdvice->SetText(FText::FromString(TEXT("Choose new Champion \n(new color choice will reset currently build deck)")));
	}
	
	if (ChampionDetails)
	{
		ChampionDetails->SetFontSize(20);
		if (Champion.Aspect.Equals(ChampionBack.Aspect))
		{
			ChampionDetails->SetText(FText::FromString(FString::Printf(TEXT("Currently:\n%s/%s \n%s"), *Champion.Name, *ChampionBack.Name, *Champion.Aspect)));
		}
		else
		{
			ChampionDetails->SetText(FText::FromString(FString::Printf(TEXT("Currently:\n%s/%s \n%s/%s"), *Champion.Name, *ChampionBack.Name, *Champion.Aspect, *ChampionBack.Aspect)));
		}
	}
	
	PopulateChampionGrid(6);
}

void UDeckBuilderClass::DisplayWarning(int32 CardIndex)
{
	if (WarningBox)
	{
		WarningBox->SetVisibility(ESlateVisibility::Visible);
	}
	TempChampionIndex = CardIndex;
}

void UDeckBuilderClass::SetNewChampion()
{
	const int32 TotalCards = CurDeck.CardFreqArray.Num();
	ChampionIndex = TempChampionIndex;
	bAreEditingChampion = false;
	CurDeck.NumCards = 1;
	CurDeck.CardFreqArray.Init(0, TotalCards);
	
	UpdatePostChampionWidget();
}

void UDeckBuilderClass::UpdateCurrentDeck(int32 CardID, bool bAreAdding)
{
	if (bAreAdding)
	{
		CurDeck.CardFreqArray[CardID]++;
		CurDeck.NumCards++;
	}
	else
	{
		CurDeck.CardFreqArray[CardID]--;
		CurDeck.NumCards--;
	}
	if (DeckNumCount)
	{
		DeckNumCount->SetText(FText::FromString(FString::Printf(TEXT("%d/%d"), CurDeck.NumCards, MaxCards)));
	}
}

int32 UDeckBuilderClass::GetCardFreq(int32 CardID)
{
	return CurDeck.CardFreqArray[CardID];
}

int32 UDeckBuilderClass::GetMaxCardNum()
{
	return CurDeck.CardLimit;
}

bool UDeckBuilderClass::DeckSpaceAvailable()
{
	return CurDeck.NumCards < MaxCards;
}

void UDeckBuilderClass::SaveDeck()
{
	CurDeck.ChampionID = ChampionIndex;
	if (DeckNameInput)
	{
		DeckNameInput->SetText(FText::GetEmpty());
	}
	
	// adds current deck to end of global decklist 
	UMopolisGameInstance* GameInstance = Cast<UMopolisGameInstance>(GetGameInstance());
	if (bAreEditingDeck)
	{
		GameInstance->GlobalDeckList.Decks[CurDeck.ID] = CurDeck;
	}
	else
	{
		GameInstance->GlobalDeckList.Decks.Add(CurDeck);
	}
	InitializeDeck();
	
	// saves the updated global deck list to disk
	GameInstance->SaveData();
}

void UDeckBuilderClass::SetDeckID(int32 DeckID)
{
	CurDeck.ID = DeckID;
}

void UDeckBuilderClass::DisableEditingBool()
{
	bAreEditingDeck = false;
}
