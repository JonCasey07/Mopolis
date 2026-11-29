// Fill out your copyright notice in the Description page of Project Settings.


#include "DeckBuilderClass.h"
#include "CardButtonClass.h"
#include "IContentBrowserSingleton.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Overlay.h"

void UDeckBuilderClass::InitializeDeck()
{
	const UMopolisGameInstance* GameInstance = Cast<UMopolisGameInstance>(GetGameInstance());
	CurDeck.NumCards = 0;
	CurDeck.CardFreqArray.Init(0, GameInstance->GlobalCardList.Cards.Num());
}

void UDeckBuilderClass::PopulateChampionGrid(const int32 NumColumns)
{
	if (SaveButton)
	{
		SaveButton->SetIsEnabled(false);
	}
	if (EditButton)
	{
		EditButton->SetIsEnabled(false);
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

void UDeckBuilderClass::UpdatePostChampionWidget()
{
	if (SaveButton)
	{
		SaveButton->SetIsEnabled(true);
	}
	if (EditButton)
	{
		EditButton->SetIsEnabled(true);
	}
	
	const UMopolisGameInstance* GameInstance =
		Cast<UMopolisGameInstance>(GetGameInstance());

	if (!GameInstance)
	{
		return;
	}

	Champion = GameInstance->GlobalCardList.Cards[ChampionIndex];
	ChampionBack = GameInstance->GlobalCardList.Cards[ChampionIndex + 1];
	
	CurDeck.NumCards = 1;
	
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
	bAreEditing = true;
	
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

void UDeckBuilderClass::DisplayWarning()
{
	if (WarningBox)
	{
		WarningBox->SetVisibility(ESlateVisibility::Visible);
	}
	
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
