// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/TargetLockComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetMathLibrary.h"
#include "Engine/World.h"
#include "Components/CapsuleComponent.h"
#include "DrawDebugHelpers.h"

// Sets default values for this component's properties
UTargetLockComponent::UTargetLockComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	bIsLocked = false;
	CurrentTarget = nullptr;
}


// Called when the game starts
void UTargetLockComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

// Called every frame
void UTargetLockComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (bIsLocked && IsValid(CurrentTarget))
	{
		ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner());
		if (OwnerCharacter && OwnerCharacter->GetController())
		{
			float DistanceToTarget = FVector::Dist(OwnerCharacter->GetActorLocation(), CurrentTarget->GetActorLocation());
			if (DistanceToTarget > MaxLockDistance * 1.2f)
			{
				ToggleLock(); 
				return;
			}

			ACharacter* TargetChar = Cast<ACharacter>(CurrentTarget);
			float TargetHeightOffset = TargetChar ? TargetChar->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() : 80.0f;

	
			FVector TargetLocation = CurrentTarget->GetActorLocation() + FVector(0.0f, 0.0f, TargetHeightOffset - 20.0f);
			FVector StartLocation = OwnerCharacter->GetActorLocation();

			FRotator TargetRotation = UKismetMathLibrary::FindLookAtRotation(StartLocation, TargetLocation);
			TargetRotation.Pitch -= 15.0f;

			TargetRotation.Pitch = FMath::Clamp(TargetRotation.Pitch, -35.0f, -5.0f);
			FRotator CurrentRotation = OwnerCharacter->GetController()->GetControlRotation();
			FRotator SmoothRotation = FMath::RInterpTo(CurrentRotation, TargetRotation, DeltaTime, CameraFollowSpeed);
			SmoothRotation.Roll = 0.0f;

			OwnerCharacter->GetController()->SetControlRotation(SmoothRotation);
		}
	}
	else if (bIsLocked && !IsValid(CurrentTarget))
	{
		bIsLocked = false;
		CurrentTarget = nullptr;

		OnTargetUnlocked.Broadcast();
	}
}
void UTargetLockComponent::ToggleLock()
{
	if (bIsLocked)
	{
		bIsLocked = false;
		CurrentTarget = nullptr;

		UE_LOG(LogTemp, Log, TEXT("LOCK: %s not locked."), *GetOwner()->GetName());

		OnTargetUnlocked.Broadcast();
	}
	else
	{
		AActor* FoundTarget = FindBestTarget();
		if (FoundTarget)
		{
			CurrentTarget = FoundTarget;
			bIsLocked = true;

			UE_LOG(LogTemp, Log, TEXT("LOCK: %s locked onto target: %s"), *GetOwner()->GetName(), *CurrentTarget->GetName());

			OnTargetLocked.Broadcast(CurrentTarget);
		}
	}
}
AActor* UTargetLockComponent::FindBestTarget()
{
	ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner());
	if (!OwnerCharacter || !OwnerCharacter->GetController()) return nullptr;
	
	float HeightOffset = OwnerCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	FVector StartLoc = OwnerCharacter->GetActorLocation() + FVector(0.0f, 0.0f, HeightOffset / 2.0f);

	FRotator CameraRot = OwnerCharacter->GetController()->GetControlRotation();
	CameraRot.Pitch = 0.0f;

	FVector ForwardVector = CameraRot.Vector();

	FVector EndLoc = StartLoc + (ForwardVector * MaxLockDistance);

	FCollisionShape SweepSphere = FCollisionShape::MakeSphere(LockRadius);

	FCollisionObjectQueryParams ObjectParams(ECollisionChannel::ECC_Pawn);

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(OwnerCharacter);

	TArray<FHitResult> HitResults;

	bool bHit = GetWorld()->SweepMultiByObjectType(
		HitResults,
		StartLoc,
		EndLoc,
		FQuat::Identity,
		ObjectParams,
		SweepSphere,
		QueryParams
	);

	//DEVELOPMENT
	DrawDebugCapsule(GetWorld(), StartLoc + (ForwardVector * (MaxLockDistance / 2.0f)), MaxLockDistance / 2.0f, LockRadius, FRotationMatrix::MakeFromZ(ForwardVector).ToQuat(), FColor::Green, false, 2.0f);
	//DEVELOPMENT
	
	AActor* BestTarget = nullptr;
	float ClosestDistance = MaxLockDistance;

	if (bHit)
	{
		for (const FHitResult& Hit : HitResults)
		{
			AActor* HitActor = Hit.GetActor();

			if (HitActor && HitActor != OwnerCharacter)
			{
				float Distance = FVector::Dist(StartLoc, HitActor->GetActorLocation());

				if (Distance < ClosestDistance)
				{
					ClosestDistance = Distance;
					BestTarget = HitActor;
				}
			}
		}
	}

	return BestTarget;
}