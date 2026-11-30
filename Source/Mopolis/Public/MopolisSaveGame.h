// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CardClass.h"
#include "GameFramework/SaveGame.h"
#include "MopolisSaveGame.generated.h"

/**
 * 
 */
UCLASS()
class MOPOLIS_API UMopolisSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, Category = "SaveData")
	FDeckList SavedDeckList;
};
