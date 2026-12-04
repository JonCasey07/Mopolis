// Fill out your copyright notice in the Description page of Project Settings.


#include "MopolisGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "MopolisSaveGame.h"

void UMopolisGameInstance::Init()
{
	Super::Init();
	
	// initializes GlobalCardList declared in header file
	InitializeCardList(GlobalCardList);
	LoadData();
	
}

void UMopolisGameInstance::InitializeCardList (FCardList& OutCardList) const
{
	const FString CardsJsonPath = FPaths::Combine(FPaths::ProjectContentDir(), TEXT("Data/cards.json"));
	FString CardsJson;
	const bool bReadFile = FFileHelper::LoadFileToString(CardsJson, *CardsJsonPath);

	const bool bLoaded = bReadFile && FCardClass::LoadCardListFromJson(CardsJson, OutCardList);
	const bool bValidResult =
		bLoaded &&
		OutCardList.Cards.Num() > 0 &&
		OutCardList.Cards[0].Name == TEXT("Vegeta") &&
		OutCardList.Cards[0].ID == 0;

	if (bValidResult)
	{
		UE_LOG(LogTemp, Log, TEXT("Card JSON load test passed. Loaded %d cards from %s."),
			OutCardList.Cards.Num(),
			*CardsJsonPath);
	}

	ensureMsgf(bValidResult, TEXT("Could not load the expected card data from Content/Data/cards.json."));
	
}

void UMopolisGameInstance::SaveData()
{
	UMopolisSaveGame* SaveInst = Cast<UMopolisSaveGame>(UGameplayStatics::CreateSaveGameObject(UMopolisSaveGame::StaticClass()));
	if (SaveInst)
	{
		SaveInst->SavedDeckList = GlobalDeckList;
		UGameplayStatics::SaveGameToSlot(SaveInst, TEXT("SaveSlot1"), 0);
	}
}

void UMopolisGameInstance::LoadData()
{
	if (UGameplayStatics::DoesSaveGameExist(TEXT("SaveSlot1"), 0))
	{
		UMopolisSaveGame* LoadedInst = Cast<UMopolisSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("SaveSlot1"), 0));
		if (LoadedInst)
		{
			GlobalDeckList = LoadedInst->SavedDeckList;
		}
	}
}
