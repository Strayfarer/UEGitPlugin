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

	TSet<FString> OwnedLocks;
	OwnedLocks.Add(OwnedFile);
	TMap<FString, FString> RemoteLocks;
	RemoteLocks.Add(OwnedFile, TEXT("Gregor"));
	RemoteLocks.Add(OtherFile, TEXT("ArtistB"));

	TestFalse(TEXT("Configured Git display name intentionally differs from Gitea username"), FString(TEXT("Gregor Sönnichsen")).Equals(RemoteLocks[OwnedFile]));
	TestEqual(TEXT("Local LFS ownership wins over mismatched display username"), GitSourceControlUtils::GetLockState(OwnedFile, RemoteLocks, OwnedLocks), ELockState::Locked);
	TestEqual(TEXT("Other user's lock remains foreign"), GitSourceControlUtils::GetLockState(OtherFile, RemoteLocks, OwnedLocks), ELockState::LockedOther);
	TestEqual(TEXT("Unlocked file remains unlocked"), GitSourceControlUtils::GetLockState(UnlockedFile, RemoteLocks, OwnedLocks), ELockState::NotLocked);

	TArray<FString> FilesToUnlock;
	GitSourceControlUtils::GetOwnedLockedFiles(Files, OwnedLocks, FilesToUnlock);

	if (TestEqual(TEXT("Only current user's remote lock is selected after state-cache loss"), FilesToUnlock.Num(), 1))
	{
		TestEqual(TEXT("Current user's remote lock path is selected"), FilesToUnlock[0], OwnedFile);
	}
	return true;
}

#endif
