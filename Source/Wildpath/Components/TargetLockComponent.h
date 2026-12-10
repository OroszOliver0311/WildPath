// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TargetLockComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTargetLockedSignature, AActor*, NewTarget);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTargetUnlockedSignature);


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class WILDPATH_API UTargetLockComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UTargetLockComponent();

	UPROPERTY(BlueprintAssignable, Category = "Target Lock Events")
	FOnTargetLockedSignature OnTargetLocked;

	UPROPERTY(BlueprintAssignable, Category = "Target Lock Events")
	FOnTargetUnlockedSignature OnTargetUnlocked;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	UFUNCTION(BlueprintCallable, Category = "Target Lock")
	void ToggleLock();

	bool GetIsLocked() const { return bIsLocked; }
	AActor* GetCurrentTarget() const { return CurrentTarget; }

protected: 
	AActor* FindBestTarget();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Target Lock Settings")
	float MaxLockDistance = 3000.0f; 

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Target Lock Settings")
	float LockRadius = 200.0f; 

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Target Lock Settings")
	float CameraFollowSpeed = 5.0f; 

	UPROPERTY(BlueprintReadOnly, Category = "Target Lock State")
	AActor* CurrentTarget;

	UPROPERTY(BlueprintReadOnly, Category = "Target Lock State")
	bool bIsLocked;
};
