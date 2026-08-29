#if WITH_DEV_AUTOMATION_TESTS

#include "GitSourceControlUtils.h"
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGitLfsRestartSafeRevertSpec, "GitSourceControl.Lfs.Revert.RestartSafeOwnedLock", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FGitLfsRestartSafeRevertSpec::RunTest(const FString& Parameters)
{
	const FString OwnedFile = TEXT("G:/Sandbox/Content/BP_Owned.uasset");
	const FString OtherFile = TEXT("G:/Sandbox/Content/BP_Other.uasset");
	const FString UnlockedFile = TEXT("G:/Sandbox/Content/BP_Unlocked.uasset");
	TArray<FString> Files;
	Files.Add(OwnedFile);
	Files.Add(OtherFile);
	Files.Add(UnlockedFile);

	TMap<FString, FString> RemoteLocks;
	RemoteLocks.Add(OwnedFile, TEXT("Gregor"));
	RemoteLocks.Add(OtherFile, TEXT("ArtistB"));

	TArray<FString> FilesToUnlock;
	GitSourceControlUtils::GetOwnedLockedFiles(Files, RemoteLocks, TEXT("Gregor"), FilesToUnlock);

	if (TestEqual(TEXT("Only current user's remote lock is selected after state-cache loss"), FilesToUnlock.Num(), 1))
	{
		TestEqual(TEXT("Current user's remote lock path is selected"), FilesToUnlock[0], OwnedFile);
	}
	return true;
}

#endif
