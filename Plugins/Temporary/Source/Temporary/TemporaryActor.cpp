#include "TemporaryActor.h"

ATemporaryActor::ATemporaryActor()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ATemporaryActor::BeginPlay()
{
	Super::BeginPlay();

	//Temporary 플러그인 모듈이 정상 동작하는지 확인용 로그
	UE_LOG(LogTemp, Warning, TEXT("[Temporary 플러그인] ATemporaryActor::BeginPlay 실행됨"));
}
