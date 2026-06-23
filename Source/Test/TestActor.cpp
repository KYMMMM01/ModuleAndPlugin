#include "TestActor.h"
#include "Engine/Engine.h" //GEngine, AddOnScreenDebugMessage 사용

ATestActor::ATestActor()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ATestActor::BeginPlay()
{
	Super::BeginPlay();

	//Test 모듈이 정상 로드되어 액터가 동작하는지 로그/화면으로 확인
	UE_LOG(LogTemp, Warning, TEXT("[Test 모듈] ATestActor::BeginPlay 실행됨"));
	if (GEngine != nullptr)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Hello from Test Module (ATestActor)!"));
	}
}
