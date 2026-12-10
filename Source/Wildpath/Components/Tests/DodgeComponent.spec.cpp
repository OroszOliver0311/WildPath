#include "Misc/AutomationTest.h"
#include "Components/DodgeComponent.h"
#include "Components/StatsComponent.h"
#include "GameFramework/Character.h"
#include "Engine/World.h"
#include "Engine/Engine.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDodgeComponentTest, "Wildpath.UnitTests.DodgeComponent", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FDodgeComponentTest::RunTest(const FString& Parameters)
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

	UDodgeComponent* DodgeComp = NewObject<UDodgeComponent>(DummyChar);
	DodgeComp->RegisterComponent();


	DummyChar->DispatchBeginPlay();

	// GIVEN: Depleted stamina
	StatsComp->currentStamina = 5.0f;

	// WHEN: We try to dodge
	DodgeComp->Server_TryDodge_Implementation();

	// THEN: Stamina should not be deducted (dodge failed)
	TestEqual(TEXT("Stamina should remain unchanged if dodge is rejected"), StatsComp->currentStamina, 5.0f);

	// GIVEN: Max stamina
	StatsComp->ResetStats();

	// WHEN: We try to dodge
	DodgeComp->Server_TryDodge_Implementation();

	// THEN: Stamina is successfully deducted
	TestEqual(TEXT("Stamina should be deducted after a successful dodge"), StatsComp->currentStamina, 90.0f);

	// TEARDOWN
	DummyChar->Destroy();

	return true;
}