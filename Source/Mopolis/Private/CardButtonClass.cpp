// Fill out your copyright notice in the Description page of Project Settings.


#include "CardButtonClass.h"
#include "Components/TextBlock.h"
#include "DeckBuilderClass.h"
#include "MopolisGameInstance.h"

void UCardButtonClass::SetCardData(const FCardData& Card)
{
	CurCardID = Card.ID;
	
	if (CardIDText)
	{
		CardIDText->SetText(FText::AsNumber(Card.ID));
	}
}

void UCardButtonClass::OnCardButtonClick()
{
	const UMopolisGameInstance* GameInstance = Cast<UMopolisGameInstance>(GetGameInstance());
	
	const TArray<FCardData>& Cards = GameInstance->GlobalCardList.Cards;
	
	bool bIsChampion = Cards[CurCardID].Class.Equals(Cards[0].Class);
	
	if (UDeckBuilderClass* DeckBuilder = GetTypedOuter<UDeckBuilderClass>())
	{
		
		if (bIsChampion)
		{
			// if editing champion and a different color champion is selected, display warning
			if (DeckBuilder->bAreEditing && !(Cards[CurCardID].Aspect.Equals(DeckBuilder->Champion.Aspect) 
				&& Cards[CurCardID + 1].Aspect.Equals(DeckBuilder->ChampionBack.Aspect)))
			{
				DeckBuilder->DisplayWarning();
			}
			else
			{
				DeckBuilder->SetChampionIndex(CurCardID);
			}
		}
	}
	
}


