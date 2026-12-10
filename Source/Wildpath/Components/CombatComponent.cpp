// Fill out your copyright notice in the Description page of Project Settings.

#include "CombatComponent.h"
#include "AWeaponBase.h"
#include "StatsComponent.h"
#include "GameFramework/Character.h"
#include "Net/UnrealNetwork.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Engine/World.h"

UCombatComponent::UCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicatedByDefault(true);
}

void UCombatComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UCombatComponent, CurrentWeapon);
	DOREPLIFETIME(UCombatComponent, bIsAttacking);
	DOREPLIFETIME(UCombatComponent, bCanDamage);
	DOREPLIFETIME(UCombatComponent, ComboCount);
	DOREPLIFETIME(UCombatComponent, bCanCombo);
}

void UCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	OwnerCharacter = Cast<ACharacter>(GetOwner());
	StatsComp = GetOwner()->FindComponentByClass<UStatsComponent>();

	// Hit detection runs on the server and reads weapon sockets and physics bodies from the animated pose.
	// By default bones are not refreshed when the character is not rendered (e.g. off-screen for the host),
	// which freezes the sword and the target's bodies, so traces miss. Keep the pose up to date on the server.
	if (GetOwner()->HasAuthority() && OwnerCharacter && OwnerCharacter->GetMesh())
	{
		OwnerCharacter->GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
	}

	if (GetOwner()->HasAuthority() && PrimaryWeaponClass)
	{
		FActorSpawnParameters Params;
		Params.Owner = GetOwner();
		CurrentWeapon = GetWorld()->SpawnActor<AAWeaponBase>(PrimaryWeaponClass, Params);
		if (CurrentWeapon && OwnerCharacter)
		{
			CurrentWeapon->AttachToComponent(OwnerCharacter->GetMesh(),
				FAttachmentTransformRules::SnapToTargetIncludingScale, FName("HandGrip_R"));
		}
	}
}

void UCombatComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (GetOwner() && GetOwner()->HasAuthority() && CurrentWeapon)
	{
		CurrentWeapon->Destroy();
		CurrentWeapon = nullptr;
	}

	Super::EndPlay(EndPlayReason);
}

void UCombatComponent::Server_PerformAttack_Implementation()
{
	if (!StatsComp || !CurrentWeapon) return;
	if (StatsComp->currentHealth <= 0.0f) return;
	if (StatsComp->currentStamina < CurrentWeapon->StaminaCost) return;

	if (!bIsAttacking)
	{
		bIsAttacking = true;
		ComboCount = 1;
		bNextAttackQueued = false;
		StatsComp->UseStamina(CurrentWeapon->StaminaCost);
		Multicast_PlayAttack(FName("Attack1"));
		return;
	}

	UAnimInstance* AnimInstance = OwnerCharacter->GetMesh()->GetAnimInstance();
	if (AnimInstance)
	{
		int32 CurrentIndex = 1;
		FString CurrentSectionStr = AnimInstance->Montage_GetCurrentSection(CurrentWeapon->AttackMontage).ToString();
		FString Prefix = TEXT("Attack");

		if (CurrentSectionStr.StartsWith(Prefix))
		{
			CurrentIndex = FCString::Atoi(*CurrentSectionStr.RightChop(Prefix.Len()));
		}

		if (ComboCount == CurrentIndex && ComboCount < CurrentWeapon->MaxCombo)
		{
			ComboCount++;
			StatsComp->UseStamina(CurrentWeapon->StaminaCost);

			if (bCanCombo && !bNextAttackQueued)
			{
				FName NextSection = FName(*FString::Printf(TEXT("%s%d"), *Prefix, ComboCount));
				AnimInstance->Montage_SetNextSection(FName(*CurrentSectionStr), NextSection, CurrentWeapon->AttackMontage);

				bNextAttackQueued = true;
				bCanCombo = false;     
			}
		}
	}
}

void UCombatComponent::Server_SetCanCombo_Implementation(bool bAllow)
{
	bCanCombo = bAllow;

	if (bAllow && !bNextAttackQueued && OwnerCharacter && CurrentWeapon)
	{
		UAnimInstance* AnimInstance = OwnerCharacter->GetMesh()->GetAnimInstance();
		if (AnimInstance)
		{
			FString CurrentSection = AnimInstance->Montage_GetCurrentSection(CurrentWeapon->AttackMontage).ToString();
			FString Prefix = TEXT("Attack");

			if (CurrentSection.StartsWith(Prefix))
			{
				int32 CurrentIndex = FCString::Atoi(*CurrentSection.RightChop(Prefix.Len()));

				if (ComboCount > CurrentIndex && CurrentIndex < CurrentWeapon->MaxCombo)
				{
					FName NextSection = FName(*FString::Printf(TEXT("%s%d"), *Prefix, CurrentIndex + 1));
					AnimInstance->Montage_SetNextSection(FName(*CurrentSection), NextSection, CurrentWeapon->AttackMontage);

					bNextAttackQueued = true;
					bCanCombo = false;  
				}
			}
		}
	}
}

void UCombatComponent::Multicast_PlayAttack_Implementation(FName SectionName)
{
	if (OwnerCharacter && CurrentWeapon && CurrentWeapon->AttackMontage)
	{
		UAnimInstance* AnimInstance = OwnerCharacter->GetMesh()->GetAnimInstance();
		if (AnimInstance)
		{
			if (!AnimInstance->Montage_IsPlaying(CurrentWeapon->AttackMontage))
			{
				OwnerCharacter->PlayAnimMontage(CurrentWeapon->AttackMontage, 1.0f, SectionName);
			}
		}
	}
}

void UCombatComponent::ResetCombat()
{
	if (bNextAttackQueued)
	{
		bNextAttackQueued = false; 
		bCanCombo = false;
		HitActors.Empty();         
		return;                   
	}

	bIsAttacking = false;
	ComboCount = 0;
	bCanDamage = false;
	bCanCombo = false;
	bNextAttackQueued = false;
	HitActors.Empty();
}

void UCombatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (GetOwner()->HasAuthority())
	{
		if (bCanDamage)
		{
			ExecuteWeaponTrace();
		}
		//Watchdog
		if (bIsAttacking && OwnerCharacter && CurrentWeapon)
		{
			UAnimInstance* AnimInstance = OwnerCharacter->GetMesh()->GetAnimInstance();

			if (AnimInstance && !AnimInstance->Montage_IsPlaying(CurrentWeapon->AttackMontage))
			{
				bIsAttacking = false;
				ComboCount = 0;
				bCanDamage = false;
				bCanCombo = false;
				bNextAttackQueued = false;
				HitActors.Empty();
			}
		}
		//Watchdog
	}
}

void UCombatComponent::Server_StartDamage_Implementation()
{
	bCanDamage = true;
	HitActors.Empty();
}

void UCombatComponent::Server_EndDamage_Implementation()
{
	bCanDamage = false;
}

void UCombatComponent::ExecuteWeaponTrace()
{
	if (!CurrentWeapon || !OwnerCharacter) return;

	FVector Start, End;
	float Radius = CurrentWeapon->TraceRadius;

	if (CurrentWeapon->WeaponType == EWeaponType::Unarmed)
	{
		Start = OwnerCharacter->GetMesh()->GetSocketLocation(CurrentWeapon->TraceStartSocket);
		End = OwnerCharacter->GetMesh()->GetSocketLocation(CurrentWeapon->TraceEndSocket);
	}
	else
	{
		if (!CurrentWeapon->GetWeaponMesh()) return;
		Start = CurrentWeapon->GetWeaponMesh()->GetSocketLocation(CurrentWeapon->TraceStartSocket);
		End = CurrentWeapon->GetWeaponMesh()->GetSocketLocation(CurrentWeapon->TraceEndSocket);
	}

	TArray<FHitResult> OutHits;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(GetOwner());
	Params.AddIgnoredActors(HitActors);

	FCollisionShape Sphere = FCollisionShape::MakeSphere(Radius);

	bool bHit = GetWorld()->SweepMultiByChannel(
		OutHits, Start, End, FQuat::Identity, ECC_Visibility, Sphere, Params
	);

	UKismetSystemLibrary::DrawDebugSphere(this, Start, Radius, 12, FLinearColor::Red, 0.1f, 1.0f);

	if (bHit)
	{
		for (auto& Hit : OutHits)
		{
			AActor* Victim = Hit.GetActor();
			if (Victim && !HitActors.Contains(Victim))
			{
				UE_LOG(LogTemp, Log, TEXT("Fight: %s hit this: %s"), *OwnerCharacter->GetName(), *Victim->GetName());
				UGameplayStatics::ApplyDamage(Victim, CurrentWeapon->BaseDamage,
					OwnerCharacter->GetController(), GetOwner(), UDamageType::StaticClass());

				HitActors.Add(Victim);
			}
		}
	}
}
void UCombatComponent::SwitchWeapon(int32 WeaponIndex)
{
	if (OwnerCharacter && OwnerCharacter->IsLocallyControlled())
	{
		Server_SwitchWeapon(WeaponIndex);
	}
}

void UCombatComponent::Server_SwitchWeapon_Implementation(int32 WeaponIndex)
{
	if (bIsAttacking) return;

	TSubclassOf<AAWeaponBase> ClassToSpawn = nullptr;

	if (WeaponIndex == 1)
	{
		ClassToSpawn = PrimaryWeaponClass;
	}
	else if (WeaponIndex == 2)
	{
		ClassToSpawn = SecondaryWeaponClass;
	}

	if (!ClassToSpawn) return;

	if (CurrentWeapon && CurrentWeapon->IsA(ClassToSpawn)) return;

	if (CurrentWeapon)
	{
		CurrentWeapon->Destroy();
		CurrentWeapon = nullptr;
	}

	FActorSpawnParameters Params;
	Params.Owner = GetOwner();
	CurrentWeapon = GetWorld()->SpawnActor<AAWeaponBase>(ClassToSpawn, Params);

	if (CurrentWeapon && OwnerCharacter)
	{
		CurrentWeapon->AttachToComponent(OwnerCharacter->GetMesh(),
			FAttachmentTransformRules::SnapToTargetIncludingScale, FName("HandGrip_R"));

		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, FString::Printf(TEXT("Weapon swapped to: %d"), WeaponIndex));
	}
}
