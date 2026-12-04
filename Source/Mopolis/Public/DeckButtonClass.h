// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CardClass.h"
#include "DeckButtonClass.generated.h"

/**
 * 
 */

class UTextBlock;
class UDeckBuilderClass;

UCLASS()
class MOPOLIS_API UDeckButtonClass : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetDeckData(const FDeck& Deck);
	void SetDeckBuilderReference(UDeckBuilderClass* InDeckBuilder);
	
	UFUNCTION(BlueprintCallable)
	void OnDeckButtonClick();
	
	UFUNCTION(BlueprintCallable)
	void OnDeleteButtonClick();
	
	UFUNCTION(BlueprintCallable)
	void OnSaveButtonClick();

protected:
	// Name must match the Text widget in WBP_CardButton.
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> DeckIDText;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> DeckName;

private:
	int32 CurDeckID;

	UPROPERTY(Transient)
	TObjectPtr<UDeckBuilderClass> DeckBuilder;
};
