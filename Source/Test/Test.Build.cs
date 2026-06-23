using UnrealBuildTool;

public class Test : ModuleRules
{
	public Test(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		//다른 모듈에서 이 모듈의 헤더(TestActor.h)를 include할 수 있도록 모듈 폴더를 공개 경로로 추가
		PublicIncludePaths.Add(ModuleDirectory);

		//헤더(.h)와 소스(.cpp) 양쪽에서 쓰는 모듈 => Public
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine" });

		//소스(.cpp)에서만 쓰는 모듈 => Private (지금은 없음)
		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
