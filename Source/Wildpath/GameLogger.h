// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GameLogger.generated.h"

/**
 * 
 */
UCLASS()
class WILDPATH_API UGameLogger : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	
	UFUNCTION(BlueprintCallable, Category = "Custom Logging")
	static void LogInfo(FString Message);

	
	UFUNCTION(BlueprintCallable, Category = "Custom Logging")
	static void LogWarning(FString Message);

	
	UFUNCTION(BlueprintCallable, Category = "Custom Logging")
	static void LogError(FString Message);
};
