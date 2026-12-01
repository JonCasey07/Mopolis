// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/UniformGridPanel.h"
#include "MopolisGameInstance.h"
#include "DeckBuilderClass.generated.h"

/**
 * 
 */

class UUniformGridPanel;
class UButton;
class UEditableText;
class UTextBlock;
class UCardButtonClass;
class UOverlay;

UCLASS()
class MOPOLIS_API UDeckBuilderClass : public UUserWidget
{
	GENERATED_BODY()
public:
	// Called at runtime to initialize deck
	UFUNCTION(BlueprintCallable, Category = "UI|Grid")
	void InitializeDeck();
	
	// Called at runtime to populate the champion grid
	UFUNCTION(BlueprintCallable, Category = "UI|Grid")
	void PopulateChampionGrid(const int32 NumColumns);
	
	// Called after champion is picked to update deck builder widget 
	UFUNCTION(BlueprintCallable, Category = "UI|Grid")
	void UpdatePostChampionWidget();

	// Sets the champion index for the deck
	UFUNCTION(BlueprintCallable, Category = "UI|Grid")
	void SetChampionIndex(const int32 InChampionIndex);
	
	// Initalizes the Champion and ChampionBack variables with ChampionIndex
	UFUNCTION(BlueprintCallable, Category = "UI|Grid")
	void SetChampion();
	
	// Called after post champion update to populate the card grid
	UFUNCTION(BlueprintCallable, Category = "UI|Grid")
	void PopulateCardGrid(const int32 NumColumns);
	
	// Called when current champion is being replaced
	UFUNCTION(BlueprintCallable, Category = "UI|Grid")
	void EditChampion();
	
	// Called when replacement champion would erase current deck build
	UFUNCTION(BlueprintCallable, Category = "UI|Grid")
	void DisplayWarning(int32 CardIndex);
	
	// Sets edited champion and clears the current working deck
	UFUNCTION(BlueprintCallable, Category = "UI|Grid")
	void SetNewChampion();
	
	// Updates CurDeck with a given Card ID
	UFUNCTION(BlueprintCallable, Category = "UI|Grid")
	void UpdateCurrentDeck(int32 CardID, bool bAreAdding);
	
	// Updates current deck name when DeckName text is edited
	UFUNCTION(BlueprintCallable, Category = "UI|Grid")
	void UpdateDeckName(FString DeckName);
	
	// Gets card frequency of a certain Card ID
	UFUNCTION(BlueprintCallable, Category = "UI|Grid")
	int32 GetCardFreq(int32 CardID);
	
	// Gets maximum number of cards you can have in this deck
	UFUNCTION(BlueprintCallable, Category = "UI|Grid")
	int32 GetMaxCardNum();
	
	// Returns true if not at max card limit
	UFUNCTION(BlueprintCallable, Category = "UI|Grid")
	bool DeckSpaceAvailable();
	
	// Saves the current working deck to Global variable and to disk
	UFUNCTION(BlueprintCallable, Category = "UI|Grid")
	void SaveDeck();
	
	// Sets the Deck ID for when editing a deck
	UFUNCTION(BlueprintCallable, Category = "UI|Grid")
	void SetDeckID(int32 DeckID);
	
	// Disables bAreEditing
	UFUNCTION(BlueprintCallable, Category = "UI|Grid")
	void DisableEditingBool();
	
	// bool for if the champion is being edited
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI|Grid")
	bool bAreEditingChampion;
	
	// bool for if the deck is being edited
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI|Grid")
	bool bAreEditingDeck;
	
	UPROPERTY(EditDefaultsOnly, Category = "UI|Grid")
	FCardData Champion;
	
	UPROPERTY(EditDefaultsOnly, Category = "UI|Grid")
	FCardData ChampionBack;

protected:
	// Name must match the GridPanel in your Widget Blueprint designer
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UUniformGridPanel> CardGrid;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SaveButton;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> DeckNumCount;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> BuilderAdvice;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ChampionDetails;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> EditButton;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UEditableText> DeckNameInput;
	
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget), Category = "UI|Grid")
	TObjectPtr<UOverlay> WarningBox;

	// Assigned child item in Widget Blueprint (WBP_GridSlot) in the Details panel
	UPROPERTY(EditDefaultsOnly, Category = "UI|Grid")
	TSubclassOf<UCardButtonClass> CardButton;
	
private:
	UPROPERTY(EditDefaultsOnly, Category = "UI|Grid")
	int32 ChampionIndex;
	
	// stores temporary champion index to possibly use if user goes through with champion edit
	UPROPERTY(EditDefaultsOnly, Category = "UI|Grid")
	int32 TempChampionIndex;
	
	UPROPERTY(EditDefaultsOnly, Category = "Player Data")
	FDeck CurDeck;
	
	UPROPERTY(EditDefaultsOnly, Category = "Player Data")
	int32 MaxCards = 60;
};
