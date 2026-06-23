#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

//플러그인 모듈 인터페이스.
//모듈이 로드/언로드되는 시점에 엔진이 Startup/Shutdown을 호출한다.
class FTemporaryModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
