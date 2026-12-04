// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CardClass.generated.h"

// struct for each individual card
USTRUCT(BlueprintType)
struct MOPOLIS_API FCardData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Name;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Description;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Aspect;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Class;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ID = 0;
};

// struct for a list of cards
USTRUCT(BlueprintType)
struct MOPOLIS_API FCardList
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FCardData> Cards;
};

USTRUCT(BlueprintType)
struct MOPOLIS_API FDeck
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ID;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Name;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<int32> CardFreqArray;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ChampionID;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 NumCards;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 CardLimit = 4;
};

USTRUCT(BlueprintType)
struct MOPOLIS_API FDeckList
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FDeck> Decks;
};

class MOPOLIS_API FCardClass
{
public:
	static bool LoadCardListFromJson(const FString& JsonString, FCardList& OutCardList);
	
	static bool SaveDeckListToJson(const FDeckList& DeckList, FString& OutJsonString);
	
	static bool LoadDeckListFromJson(const FString& JsonString, FDeckList& OutDeckList);

};
