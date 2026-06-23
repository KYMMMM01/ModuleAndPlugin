#include "Temporary.h"

#define LOCTEXT_NAMESPACE "FTemporaryModule"

void FTemporaryModule::StartupModule()
{
	//플러그인 모듈이 메모리에 로드될 때 호출
	UE_LOG(LogTemp, Warning, TEXT("[Temporary 플러그인] StartupModule 호출됨"));
}

void FTemporaryModule::ShutdownModule()
{
	//플러그인 모듈이 언로드될 때 호출
	UE_LOG(LogTemp, Warning, TEXT("[Temporary 플러그인] ShutdownModule 호출됨"));
}

#undef LOCTEXT_NAMESPACE

//이 클래스를 Temporary 플러그인의 모듈로 등록
IMPLEMENT_MODULE(FTemporaryModule, Temporary)
