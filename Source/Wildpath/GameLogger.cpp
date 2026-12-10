// Fill out your copyright notice in the Description page of Project Settings.


#include "GameLogger.h"

void UGameLogger::LogInfo(FString Message)
{
	
	UE_LOG(LogTemp, Log, TEXT("%s"), *Message);
}

void UGameLogger::LogWarning(FString Message)
{
	UE_LOG(LogTemp, Warning, TEXT("%s"), *Message);
}

void UGameLogger::LogError(FString Message)
{
	UE_LOG(LogTemp, Error, TEXT("%s"), *Message);
}
