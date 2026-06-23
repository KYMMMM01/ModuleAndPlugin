# ModuleAndPlugin

언리얼에서 모듈(Test)과 플러그인(Temporary)을 직접 만들어 프로젝트에 연결한 과정.

## 1. Test 모듈 만들기

- `Source/Test`에 `Test.Build.cs`, `Test.h`, `Test.cpp` 생성
- `Test.Build.cs`에 의존 모듈(`Core`, `CoreUObject`, `Engine`) 선언
- `Test.cpp`에 일반 모듈 매크로 선언 (게임 모듈의 `IMPLEMENT_PRIMARY_GAME_MODULE`과 다름)

  ```cpp
  IMPLEMENT_MODULE(FDefaultModuleImpl, Test);
  ```
- `ModuleAndPlugin.Target.cs` / `ModuleAndPluginEditor.Target.cs`의 `ExtraModuleNames`에 `"Test"` 추가
- `.uproject`의 `Modules`에 `Test` 추가 (`LoadingPhase`는 `PreDefault` — 기본 모듈보다 먼저 로드)

## 2. 모듈 간 참조 (Test → 기본 모듈)

- `Test` 모듈에 `ATestActor`를 만들고 `BeginPlay`에서 로그 출력
- 다른 모듈에서 헤더를 쓸 수 있게 공개 설정
  - 클래스를 `TEST_API`로 내보내고
  - `Test.Build.cs`에 `PublicIncludePaths.Add(ModuleDirectory);` 추가
- `ModuleAndPlugin.Build.cs`의 `PrivateDependencyModuleNames`에 `"Test"` 추가
- `ModuleAndPluginCharacter::BeginPlay`에서 `SpawnActor<ATestActor>()`로 스폰

## 3. Temporary 플러그인 만들기

- `Plugins/Temporary`에 `Temporary.uplugin`, `Content/`, `Source/Temporary/` 구성
- `Source/Temporary`에 `Temporary.Build.cs`와 모듈 인터페이스 구현

  ```cpp
  void FTemporaryModule::StartupModule();   // 모듈 로드 시
  void FTemporaryModule::ShutdownModule();  // 모듈 언로드 시
  IMPLEMENT_MODULE(FTemporaryModule, Temporary)
  ```
- `.uproject`의 `Plugins`에 `Temporary`를 `Enabled: true`로 등록
