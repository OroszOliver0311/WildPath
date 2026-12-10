#include "Misc/AutomationTest.h"
#include "Components/CombatComponent.h"
#include "Components/StatsComponent.h"
#include "AWeaponBase.h"
#include "GameFramework/Character.h"
#include "Engine/World.h"
#include "Engine/Engine.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatComponentTest, "Wildpath.UnitTests.CombatComponent", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FCombatComponentTest::RunTest(const FString& Parameters)
{
	UWorld* TestWorld = nullptr;
	if (GEngine)
	{
		for (const FWorldContext& Context : GEngine->GetWorldContexts())
		{
			if (Context.WorldType == EWorldType::Editor)
			{
				TestWorld = Context.World();
				break;
			}
		}
	}

	if (!TestWorld) return false;

	ACharacter* DummyChar = TestWorld->SpawnActor<ACharacter>();
	if (!DummyChar) return false;

	DummyChar->SetRole(ROLE_Authority);

	UStatsComponent* StatsComp = NewObject<UStatsComponent>(DummyChar);
	StatsComp->RegisterComponent();

	UCombatComponent* CombatComp = NewObject<UCombatComponent>(DummyChar);
	CombatComp->RegisterComponent();
	DummyChar->DispatchBeginPlay();

	AAWeaponBase::StaticClass()->ClassFlags &= ~CLASS_Abstract;

	FActorSpawnParameters SpawnParams;
	AAWeaponBase* DummyWeapon = TestWorld->SpawnActor<AAWeaponBase>(AAWeaponBase::StaticClass(), SpawnParams);

	AAWeaponBase::StaticClass()->ClassFlags |= CLASS_Abstract;

	if (DummyWeapon)
	{
		DummyWeapon->StaminaCost = 30.0f;
		CombatComp->CurrentWeapon = DummyWeapon;
	}

	// GIVEN: Depleted stamina
	StatsComp->currentStamina = 10.0f;
	CombatComp->bIsAttacking = false;

	// WHEN: We try to perform an attack
	CombatComp->Server_PerformAttack_Implementation();

	// THEN: The attack state remains false
	TestFalse(TEXT("Attack should be rejected and bIsAttacking remains false if stamina is insufficient"), CombatComp->bIsAttacking);

	// GIVEN: Max stamina
	StatsComp->currentStamina = 100.0f;
	CombatComp->bIsAttacking = false;

	// WHEN: We perform an attack
	CombatComp->Server_PerformAttack_Implementation();

	// THEN: Stamina is deducted and attack state variables are updated
	TestEqual(TEXT("Stamina should be deducted after a successful attack"), StatsComp->currentStamina, 70.0f);
	TestTrue(TEXT("bIsAttacking should be set to true upon a successful attack"), CombatComp->bIsAttacking);
	TestEqual(TEXT("ComboCount should be set to 1 upon the first attack"), CombatComp->ComboCount, 1);

	// TEARDOWN: Clean up the dummy actors
	if (DummyWeapon) DummyWeapon->Destroy();
	DummyChar->Destroy();

	return true;
}