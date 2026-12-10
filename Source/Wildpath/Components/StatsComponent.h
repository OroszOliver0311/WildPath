// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StatsComponent.generated.h"
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChangedSignature, float, CurrentHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnStaminaChangedSignature, float, CurrentStamina, float, MaxStamina);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeathSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTakeHitSignature);


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class WILDPATH_API UStatsComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UStatsComponent();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	UFUNCTION()
	void OnRep_Health();

	UFUNCTION()
	void OnRep_Stamina();

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Replicated, Category="Stats")
	float maxHealth;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, ReplicatedUsing = OnRep_Health, Category = "Stats")
	float currentHealth;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Replicated, Category = "Stats")
	float maxStamina;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, ReplicatedUsing = OnRep_Stamina, Category = "Stats")
	float currentStamina;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float staminaRegenRate;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Stats")
	bool bCanRegenStamina;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float StaminaRegenDelay;
	
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnHealthChangedSignature OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnStaminaChangedSignature OnStaminaChanged;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnDeathSignature OnDeath;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnTakeHitSignature OnTakeHit;
	
	
	
	FTimerHandle StaminaRegenTimerHandle;
	
	void StartStaminaRegen();
	
	
	
	
	UFUNCTION(BlueprintCallable, Category = "Stats")
	void TakeDamage(float DamageAmount);
	
	UFUNCTION(BlueprintCallable, Category = "Stats")
	bool UseStamina(float Amount);
	
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_Death();

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void ResetStats();





};

