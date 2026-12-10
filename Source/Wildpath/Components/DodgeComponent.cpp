// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/DodgeComponent.h"
#include "GameFramework/Character.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "StatsComponent.h"
// Sets default values for this component's properties
UDodgeComponent::UDodgeComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UDodgeComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UDodgeComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UDodgeComponent::StartDodge()
{

	Server_TryDodge();
}
void UDodgeComponent::Server_TryDodge_Implementation()
{
	ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner());
	if (!OwnerCharacter) return;
	UAnimInstance* AnimInstance = OwnerCharacter->GetMesh()->GetAnimInstance();
	if (AnimInstance)
	{
		if (AnimInstance->IsAnyMontagePlaying()) return;
		
	}
	
	
	
	UStatsComponent* Stats = OwnerCharacter->FindComponentByClass<UStatsComponent>();
	if (Stats)
	{

		if (!Stats->UseStamina(staminaCost)) {

			UE_LOG(LogTemp, Log, TEXT("DODGE: %s CAN'T NOT ENOUGH STAMINA!"), *OwnerCharacter->GetName());

			return;
		}
	}

	
	FVector Velocity = OwnerCharacter->GetVelocity();
	UAnimMontage* SelectedMontage = DodgeBackwardMontage; 

	if (!Velocity.IsNearlyZero())
	{
		FVector Forward = OwnerCharacter->GetActorForwardVector(); 
		FVector Right = OwnerCharacter->GetActorRightVector();     
		FVector MoveDir = Velocity.GetSafeNormal();                

		float ForwardDot = FVector::DotProduct(Forward, MoveDir);
		float RightDot = FVector::DotProduct(Right, MoveDir);

		if (FMath::Abs(ForwardDot) > FMath::Abs(RightDot))
		{
			
			SelectedMontage = (ForwardDot > 0) ? DodgeForwardMontage : DodgeBackwardMontage;
		}
		else
		{
			SelectedMontage = (RightDot > 0) ? DodgeRightMontage : DodgeLeftMontage;
		}
	}


	if (SelectedMontage)
	{
		
		UE_LOG(LogTemp, Log, TEXT("DODGE: %s successfully dodged (Animation: %s)"), *OwnerCharacter->GetName(), *SelectedMontage->GetName());

		Multicast_PlayDodgeAnim(SelectedMontage);
	}
}
void UDodgeComponent::Multicast_PlayDodgeAnim_Implementation(UAnimMontage* MontageToPlay)
{
	ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner());
	if (OwnerCharacter && MontageToPlay)
	{
		OwnerCharacter->PlayAnimMontage(MontageToPlay);
	}
}