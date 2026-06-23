#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TestActor.generated.h"

//Test 모듈에 속한 액터.
//다른 모듈(기본 게임 모듈)에서 참조할 수 있도록 TEST_API로 내보낸다.
UCLASS()
class TEST_API ATestActor : public AActor
{
	GENERATED_BODY()

public:
	ATestActor();

protected:
	virtual void BeginPlay() override;
};
