// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DeckListClass.generated.h"

/**
 * 
 */


class UUniformGridPanel;
class UDeckButtonClass;
class UDeckBuilderClass;

UCLASS()
class MOPOLIS_API UDeckListClass : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	// Populates list of decks
	UFUNCTION(BlueprintCallable)
	void PopulateDeckList();

	UFUNCTION(BlueprintCallable)
	void AssignDeckBuilder(UDeckBuilderClass* InDeckBuilder);
	
protected:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UUniformGridPanel> DeckGrid;
	
	UPROPERTY(EditDefaultsOnly, Category = "UI|Grid")
	TSubclassOf<UDeckButtonClass> DeckButton;
};
