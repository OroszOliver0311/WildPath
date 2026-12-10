// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AWeaponBase.generated.h"


UENUM(BlueprintType)
enum class EWeaponType : uint8 {
	Sword1H UMETA(DisplayName = "One Handed Sword"),
	Unarmed UMETA(DisplayName = "Unarmed")
};


UCLASS(Abstract)
class WILDPATH_API AAWeaponBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AAWeaponBase();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Components")
	class UStaticMeshComponent* WeaponMesh;

public:	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon Settings")
	EWeaponType WeaponType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon Stats")
	float BaseDamage = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon Stats")
	float StaminaCost = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon Stats")
	float TraceRadius = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon Trace")
	FName TraceStartSocket = FName("Socket_Start");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon Trace")
	FName TraceEndSocket = FName("Socket_End");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat Stats")
	int32 MaxCombo = 3; 
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon Animations")
	class UAnimMontage* AttackMontage;

	FORCEINLINE class UStaticMeshComponent* GetWeaponMesh() const { return WeaponMesh; }

};
