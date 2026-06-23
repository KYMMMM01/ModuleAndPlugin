# ModuleAndPlugin — 언리얼 모듈과 플러그인 만들기

언리얼 엔진의 프로젝트 구조를 학습하기 위해 직접 **모듈(Test)** 과 **플러그인(Temporary)** 을 만들고 프로젝트에 연결한 Third Person 기반 C++ 프로젝트.

- 엔진: Unreal Engine 5.5
- 베이스: Third Person (C++)

## 모듈 vs 플러그인

- **모듈(Module):** 소스코드의 묶음이자 빌드 단위. 독자적으로 빌드·실행할 수 없고 프로젝트에 포함되어야 한다.
- **플러그인(Plugin):** 모듈 + 콘텐츠(uasset)를 묶은 재사용 단위. 다른 프로젝트로 이식하기 쉽다.
- 관리 계층: **솔루션 - 프로젝트/플러그인 - 모듈 - 소스코드**

## 프로젝트 구조

| 경로 | 설명 |
|---|---|
| `Source/ModuleAndPlugin` | 기본 게임 모듈 (Primary Game Module) |
| `Source/Test` | 직접 만든 일반 모듈 |
| `Plugins/Temporary` | 직접 만든 플러그인 (모듈 + Content) |

## 1. Test 모듈 만들기

1. `Source/Test`에 `Test.Build.cs`, `Test.h`, `Test.cpp` 생성.
2. `Test.Build.cs`에 의존 모듈(`Core`, `CoreUObject`, `Engine`) 선언.
3. `Test.cpp`에 일반 모듈 매크로 선언 — 기본 게임 모듈의 `IMPLEMENT_PRIMARY_GAME_MODULE`과 구분된다.

   ```cpp
   IMPLEMENT_MODULE(FDefaultModuleImpl, Test);
   ```
4. 빌드 대상/프로젝트에 등록.
   - `ModuleAndPlugin.Target.cs`, `ModuleAndPluginEditor.Target.cs`의 `ExtraModuleNames`에 `"Test"` 추가.
   - `.uproject`의 `Modules`에 `Test` 추가 (`LoadingPhase: PreDefault` — 기본 모듈보다 먼저 로드).
5. `.uproject` 우클릭 → `Generate Visual Studio project files`로 솔루션 갱신.

## 2. 모듈 간 참조 (Test → 기본 모듈)

- `Test` 모듈에 `ATestActor`(Actor)를 만들고 `BeginPlay`에서 로그/화면 메시지를 출력.
- 다른 모듈이 헤더를 include할 수 있도록 공개 설정.
  - 클래스를 `TEST_API`로 내보낸다.
  - `Test.Build.cs`에 `PublicIncludePaths.Add(ModuleDirectory);` 추가 (모듈 폴더를 공개 경로로).
- 기본 모듈에서 참조.
  - `ModuleAndPlugin.Build.cs`의 `PrivateDependencyModuleNames`에 `"Test"` 추가.
  - `ModuleAndPluginCharacter::BeginPlay`에서 `SpawnActor<ATestActor>()` 호출.

## 3. Temporary 플러그인 만들기

1. `Plugins/Temporary`에 `Temporary.uplugin`, `Content/`, `Source/Temporary/` 구성.
2. `Temporary.uplugin`에 메타데이터와 포함 모듈 정보를 JSON으로 작성.
3. `Source/Temporary`에 `Temporary.Build.cs`와 모듈 인터페이스를 구현.

   ```cpp
   class FTemporaryModule : public IModuleInterface
   {
       virtual void StartupModule() override;   // 모듈 로드 시
       virtual void ShutdownModule() override;  // 모듈 언로드 시
   };
   IMPLEMENT_MODULE(FTemporaryModule, Temporary)
   ```
4. `.uproject`의 `Plugins`에 `Temporary`를 `Enabled: true`로 등록.

## 확인 방법

1. 솔루션 빌드 후 에디터 실행.
2. 콘텐츠 브라우저 > C++ Classes에서 `Test`의 `ATestActor`, 플러그인의 `ATemporaryActor`가 보이는지 확인.
3. Play 시 화면에 `Hello from Test Module (ATestActor)!` 메시지와 Output Log 출력 확인.
