// Fill out your copyright notice in the Description page of Project Settings.


#include "CardClass.h"
#include "JsonObjectConverter.h"

bool FCardClass::LoadCardListFromJson(const FString& JsonString, FCardList& OutCardList)
{
	if (!FJsonObjectConverter::JsonObjectStringToUStruct(
		JsonString, 
		&OutCardList,
		0,
		0))
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to parse card list JSON."));
		return false;
	}

	return true;
}

bool FCardClass::SaveDeckListToJson(const FDeckList& DeckList, FString& OutJsonString)
{
	if (!FJsonObjectConverter::UStructToJsonObjectString(
		DeckList,
		OutJsonString,
		0,
		0))
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to save decklist to JSON string."));
		return false;
	}
	return true;
}

bool FCardClass::LoadDeckListFromJson(const FString& JsonString, FDeckList& OutDeckList)
{
	if (!FJsonObjectConverter::JsonObjectStringToUStruct(
		JsonString, 
		&OutDeckList,
		0,
		0))
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to parse decklist JSON."));
		return false;
	}
	
	return true;
}
