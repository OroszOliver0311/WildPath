#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CombatComponent.generated.h"


class AAWeaponBase;
class ACharacter;
class UStatsComponent;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class WILDPATH_API UCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UCombatComponent();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;


	UPROPERTY(EditAnywhere, Category = "Combat | Settings")
	TSubclassOf<AAWeaponBase> PrimaryWeaponClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat | Settings")
	TSubclassOf<class AAWeaponBase> SecondaryWeaponClass;
	
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void SwitchWeapon(int32 WeaponIndex);

	UFUNCTION(Server, Reliable)
	void Server_SwitchWeapon(int32 WeaponIndex);


	
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Combat | State")
	AAWeaponBase* CurrentWeapon;

	UPROPERTY(Replicated)
	bool bIsAttacking = false;

	UPROPERTY(Replicated)
	bool bCanDamage = false;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Combat | State")
	int32 ComboCount = 0;

	UPROPERTY(Replicated)
	bool bCanCombo = false;
	
	UFUNCTION(BlueprintCallable, Server, Reliable)
	void Server_PerformAttack();

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayAttack(FName SectionName);

	UFUNCTION(BlueprintCallable, Server, Reliable)
	void Server_StartDamage();

	UFUNCTION(BlueprintCallable, Server, Reliable)
	void Server_EndDamage();

	UFUNCTION(BlueprintCallable)
	void ResetCombat();
	
	UFUNCTION(BlueprintCallable, Server, Reliable)
	void Server_SetCanCombo(bool bAllow);

	bool bNextAttackQueued = false;
private:
	void ExecuteWeaponTrace();

	UPROPERTY()
	ACharacter* OwnerCharacter;

	UPROPERTY()
	UStatsComponent* StatsComp;

	UPROPERTY()
	TArray<AActor*> HitActors;
};