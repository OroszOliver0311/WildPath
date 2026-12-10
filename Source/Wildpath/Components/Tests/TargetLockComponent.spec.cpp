#include "Misc/AutomationTest.h"
#include "Components/TargetLockComponent.h"
#include "GameFramework/Character.h"
#include "AIController.h"
#include "Engine/World.h"
#include "Engine/Engine.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTargetLockComponentTest, "Wildpath.UnitTests.TargetLockComponent", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FTargetLockComponentTest::RunTest(const FString& Parameters)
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

	ACharacter* DummyPlayer = TestWorld->SpawnActor<ACharacter>();
	if (!DummyPlayer) return false;

	AAIController* Controller = TestWorld->SpawnActor<AAIController>();
	if (Controller) Controller->Possess(DummyPlayer);

	UTargetLockComponent* TargetLockComp = NewObject<UTargetLockComponent>(DummyPlayer);
	TargetLockComp->RegisterComponent();
	DummyPlayer->DispatchBeginPlay();

	// WHEN: We try to lock on to empty space
	TargetLockComp->ToggleLock();

	// THEN: It should remain unlocked
	TestFalse(TEXT("Should not lock when no targets are nearby"), TargetLockComp->GetIsLocked());
	TestNull(TEXT("CurrentTarget should be null"), TargetLockComp->GetCurrentTarget());



	// GIVEN: A Dummy Enemy exactly 500 units in front of the player
	ACharacter* DummyEnemy = TestWorld->SpawnActor<ACharacter>();
	if (DummyEnemy)
	{
		DummyEnemy->SetActorLocation(DummyPlayer->GetActorLocation() + FVector(500.0f, 0.0f, 0.0f));

		DummyEnemy->UpdateComponentTransforms();
	}

	// WHEN: We try to lock on again
	TargetLockComp->ToggleLock();

	// THEN: It should successfully find and lock onto the Dummy Enemy
	TestTrue(TEXT("Should lock onto the nearby enemy"), TargetLockComp->GetIsLocked());
	TestEqual(TEXT("CurrentTarget should be the DummyEnemy"), TargetLockComp->GetCurrentTarget(), (AActor*)DummyEnemy);


	// WHEN: We toggle again while already locked
	TargetLockComp->ToggleLock();

	// THEN: It should release the target
	TestFalse(TEXT("Should unlock after the second toggle"), TargetLockComp->GetIsLocked());
	TestNull(TEXT("CurrentTarget should be cleared"), TargetLockComp->GetCurrentTarget());


	// TEARDOWN
	if (DummyEnemy) DummyEnemy->Destroy();
	if (Controller) Controller->Destroy();
	DummyPlayer->Destroy();

	return true;
}