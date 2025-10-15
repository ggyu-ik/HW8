#pragma once

#include "CoreMinimal.h"
#include "BaseItem.h"
#include "SlowItem.generated.h"

UCLASS()
class UNREAL_CPP_STUDY_API ASlowItem : public ABaseItem
{
	GENERATED_BODY()
	
public:
	ASlowItem();
	virtual void ActivateItem(AActor* Activator) override;
};
