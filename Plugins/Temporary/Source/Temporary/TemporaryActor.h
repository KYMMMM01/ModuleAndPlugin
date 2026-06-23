#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TemporaryActor.generated.h"

//Temporary 플러그인에 속한 액터.
//빌드 후 콘텐츠 브라우저의 C++ 클래스 > Temporary 에서 확인할 수 있다.
UCLASS()
class TEMPORARY_API ATemporaryActor : public AActor
{
	GENERATED_BODY()

public:
	ATemporaryActor();

protected:
	virtual void BeginPlay() override;
};
