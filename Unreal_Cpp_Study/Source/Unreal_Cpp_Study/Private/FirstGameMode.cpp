#include "FirstGameMode.h"
#include "JinCharacter.h"
#include "JinPlayerController.h"
#include "JinGameState.h"

AFirstGameMode::AFirstGameMode()
{
	DefaultPawnClass = AFirstGameMode::StaticClass();
	PlayerControllerClass = AJinPlayerController::StaticClass();
	GameStateClass = AJinGameState::StaticClass();
}
