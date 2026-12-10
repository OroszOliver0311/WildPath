// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/StatsComponent.h"
#include "Net/UnrealNetwork.h"
#include "Engine/World.h"
#include "TimerManager.h"

// Sets default values for this component's properties
UStatsComponent::UStatsComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicatedByDefault(true);
	
	maxHealth = 100.0f;
	currentHealth = 100.0f;

	maxStamina = 100.0f;
	currentStamina = 100.0f; 

	staminaRegenRate = 5.0f; 
	StaminaRegenDelay = 1.0f; 
	bCanRegenStamina = true;  
}
void UStatsComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UStatsComponent, maxHealth);
	DOREPLIFETIME(UStatsComponent, currentHealth);
	DOREPLIFETIME(UStatsComponent, maxStamina);
	DOREPLIFETIME(UStatsComponent, currentStamina);
}



// Called when the game starts
void UStatsComponent::BeginPlay()
{
	Super::BeginPlay();
	if (GetOwner() && GetOwner()->HasAuthority())
	{
		currentHealth = maxHealth;
		currentStamina = maxStamina;
	}
	
}


// Called every frame
void UStatsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	
	if (GetOwner() && GetOwner()->HasAuthority())
	{
		if (bCanRegenStamina && currentStamina < maxStamina && currentHealth >= 0.0f)
		{
			currentStamina = FMath::Clamp(currentStamina + (staminaRegenRate * DeltaTime), 0.0f, maxStamina);

			
			OnStaminaChanged.Broadcast(currentStamina, maxStamina);
		}
	}
}

void UStatsComponent::StartStaminaRegen()
{
	
	bCanRegenStamina = true;
}

void UStatsComponent::TakeDamage(float DamageAmount)
{
	if (GetOwner() && !GetOwner()->HasAuthority()) return;
	
	if (currentHealth <= 0.0f) return;

	currentHealth = FMath::Clamp(currentHealth - DamageAmount, 0.0f, maxHealth);
	
	UE_LOG(LogTemp, Log, TEXT("HIT: %s took %f damage! Remaining HP: %f"), *GetOwner()->GetName(), DamageAmount, currentHealth);
	
	
	OnTakeHit.Broadcast();
	OnHealthChanged.Broadcast(currentHealth, maxHealth);
	


	if (currentHealth <= 0.0f) {
		
		UE_LOG(LogTemp, Log, TEXT("DEATH: %s has died!"), *GetOwner()->GetName());

		bCanRegenStamina = false;
		GetWorld()->GetTimerManager().ClearTimer(StaminaRegenTimerHandle);
		Multicast_Death();
	}
		
}

bool UStatsComponent::UseStamina(float Amount)
{
	if (GetOwner() && !GetOwner()->HasAuthority()) return false;
	if (currentHealth <= 0.0f) return false;
	if (currentStamina >= Amount)
	{
		currentStamina -= Amount;
		bCanRegenStamina = false;
		GetWorld()->GetTimerManager().SetTimer(
			StaminaRegenTimerHandle, 
			this, 
			&UStatsComponent::StartStaminaRegen, 
			StaminaRegenDelay, 
			false
		);
		OnStaminaChanged.Broadcast(currentStamina, maxStamina);
		return true;
	}
	return false;
}
void UStatsComponent::OnRep_Health()
{
	OnHealthChanged.Broadcast(currentHealth, maxHealth);
}

void UStatsComponent::OnRep_Stamina()
{
	
	OnStaminaChanged.Broadcast(currentStamina, maxStamina);
}

void UStatsComponent::Multicast_Death_Implementation()
{
	OnDeath.Broadcast();
}

void UStatsComponent::ResetStats()
{
	if (GetOwner() && !GetOwner()->HasAuthority()) return;

	currentHealth = maxHealth;
	currentStamina = maxStamina;
	bCanRegenStamina = true;
	OnHealthChanged.Broadcast(currentHealth, maxHealth);
	OnStaminaChanged.Broadcast(currentStamina, maxStamina);
}