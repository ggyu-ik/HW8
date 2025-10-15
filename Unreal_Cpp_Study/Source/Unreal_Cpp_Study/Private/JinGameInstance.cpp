#include "JinGameInstance.h"

UJinGameInstance::UJinGameInstance()
{
	TotalScore = 0;
	CurrentLevelIndex = 0;
	HP = 0;
}

void UJinGameInstance::AddToScore(int32 Amount)
{
	TotalScore += Amount;
}