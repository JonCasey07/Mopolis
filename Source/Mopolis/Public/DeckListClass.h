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
class UTextBlock;
class UButton;

UCLASS()
class MOPOLIS_API UDeckListClass : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	// Populates list of decks
	UFUNCTION(BlueprintCallable)
	void PopulateDeckList();

	// Assigns Current DeckBuilder instance to deck buttons
	UFUNCTION(BlueprintCallable)
	void AssignDeckBuilder(UDeckBuilderClass* InDeckBuilder);
	
	// Clears all decks from Global Variable and Disk
	UFUNCTION(BlueprintCallable)
	void ClearAllDecks();
	
	// Clears save decks from Global Variable
	UFUNCTION(BlueprintCallable)
	void SaveAllDecks();
	
	// Loads deck(s) from Json string
	UFUNCTION(BlueprintCallable)
	void LoadDeckList();
	
protected:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UUniformGridPanel> DeckGrid;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ClearDecksButton;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SaveDecksButton;
	
	UPROPERTY(EditDefaultsOnly, Category = "UI|Grid")
	TSubclassOf<UDeckButtonClass> DeckButton;
};
