// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DodgeComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class WILDPATH_API UDodgeComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UDodgeComponent();
	
	UFUNCTION(BlueprintCallable, Category = "Dodge")
	void StartDodge();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dodge Settings")
	float staminaCost = 10.0f;

	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dodge Settings|Animations")
	UAnimMontage* DodgeForwardMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dodge Settings|Animations")
	UAnimMontage* DodgeBackwardMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dodge Settings|Animations")
	UAnimMontage* DodgeLeftMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dodge Settings|Animations")
	UAnimMontage* DodgeRightMontage;

	UFUNCTION(Server, Reliable)
	void Server_TryDodge();

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayDodgeAnim(UAnimMontage* MontageToPlay);

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
