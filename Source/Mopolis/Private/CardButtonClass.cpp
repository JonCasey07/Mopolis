// Fill out your copyright notice in the Description page of Project Settings.


#include "CardButtonClass.h"
#include "Components/TextBlock.h"
#include "DeckBuilderClass.h"
#include "MopolisGameInstance.h"
#include "Components/Overlay.h"

void UCardButtonClass::SetCardData(const FCardData& Card)
{
	CurCardID = Card.ID;
	
	if (CardIDText)
	{
		CardIDText->SetText(FText::AsNumber(Card.ID));
	}
	
	UDeckBuilderClass* DeckBuilder = GetTypedOuter<UDeckBuilderClass>();
	if (NumCardOverlay && DeckBuilder)
	{
		if (DeckBuilder->GetCardFreq(CurCardID) == 0)
		{
			NumCardOverlay->SetVisibility(ESlateVisibility::Collapsed);
		}
		else
		{
			if (NumCardOverlay->GetVisibility() != ESlateVisibility::SelfHitTestInvisible)
			{
				NumCardOverlay->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
			}
			if (NumeratorText)
			{
				NumeratorText->SetText(FText::AsNumber(DeckBuilder->GetCardFreq(CurCardID)));
			}
			if (DenominatorText)
			{
				DenominatorText->SetText(FText::AsNumber(DeckBuilder->GetMaxCardNum()));
			}
		}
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
			if (DeckBuilder->bAreEditingChampion && !(Cards[CurCardID].Aspect.Equals(DeckBuilder->Champion.Aspect) 
				&& Cards[CurCardID + 1].Aspect.Equals(DeckBuilder->ChampionBack.Aspect)))
			{
				DeckBuilder->DisplayWarning(CurCardID);
			}
			else
			{
				DeckBuilder->SetChampionIndex(CurCardID);
			}
		}
		else
		{
			if (DeckBuilder->GetCardFreq((CurCardID)) < DeckBuilder->GetMaxCardNum() && DeckBuilder->DeckSpaceAvailable())
			{
				DeckBuilder->UpdateCurrentDeck(CurCardID, true);
				if (NumCardOverlay->GetVisibility() != ESlateVisibility::SelfHitTestInvisible)
				{
					NumCardOverlay->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
				}
				if (NumeratorText)
				{
					NumeratorText->SetText(FText::AsNumber(DeckBuilder->GetCardFreq(CurCardID)));
				}
				if (DenominatorText)
				{
					DenominatorText->SetText(FText::AsNumber(DeckBuilder->GetMaxCardNum()));
				}
			}
		}
	}
}

void UCardButtonClass::OnRemoveButtonClick()
{
	if (UDeckBuilderClass* DeckBuilder = GetTypedOuter<UDeckBuilderClass>())
	{
		DeckBuilder->UpdateCurrentDeck(CurCardID, false);
		if (NumeratorText)
		{
			NumeratorText->SetText(FText::AsNumber(DeckBuilder->GetCardFreq(CurCardID)));
		}
		if (DenominatorText)
		{
			DenominatorText->SetText(FText::AsNumber(DeckBuilder->GetMaxCardNum()));
		}
		if (DeckBuilder->GetCardFreq(CurCardID) == 0)
		{
			if (NumCardOverlay)
			{
				NumCardOverlay->SetVisibility(ESlateVisibility::Collapsed);
			}
		}
	}
}


