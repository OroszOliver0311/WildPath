#include "Misc/AutomationTest.h"
#include "Components/StatsComponent.h"
#include "GameFramework/Character.h"
#include "Engine/World.h"
#include "Engine/Engine.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStatsComponentTest, "Wildpath.UnitTests.StatsComponent", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FStatsComponentTest::RunTest(const FString& Parameters)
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


	ACharacter* DummyActor = TestWorld->SpawnActor<ACharacter>();
	if (!DummyActor) return false;


	DummyActor->SetRole(ROLE_Authority);

	UStatsComponent* StatsComp = NewObject<UStatsComponent>(DummyActor);
	StatsComp->RegisterComponent();
	DummyActor->DispatchBeginPlay();

	// THEN: Check initialization values
	TestEqual(TEXT("Initial health should be 100.0"), StatsComp->currentHealth, 100.0f);
	TestEqual(TEXT("Initial stamina should be 100.0"), StatsComp->currentStamina, 100.0f);

	// WHEN: Taking normal damage
	StatsComp->TakeDamage(30.0f);

	// THEN: Health reduction check
	TestEqual(TEXT("Health should be 70.0 after taking 30.0 damage"), StatsComp->currentHealth, 70.0f);

	// WHEN: Taking overkill damage
	StatsComp->TakeDamage(100.0f);

	// THEN: Health clamp check
	TestEqual(TEXT("Health should not drop below 0.0"), StatsComp->currentHealth, 0.0f);

	StatsComp->ResetStats();

	// WHEN: Using affordable stamina
	bool bSuccess = StatsComp->UseStamina(20.0f);

	// THEN: Stamina check
	TestTrue(TEXT("UseStamina should succeed when enough stamina is available"), bSuccess);
	TestEqual(TEXT("Stamina should be 80.0 after using 20.0"), StatsComp->currentStamina, 80.0f);

	// TEARDOWN: Clean up the dummy actor
	DummyActor->Destroy();

	return true;
}