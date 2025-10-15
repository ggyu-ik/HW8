#include "SlowItem.h"
#include "JinCharacter.h"

ASlowItem::ASlowItem()
{
	ItemType = "SlowItem";
}

void ASlowItem::ActivateItem(AActor* Activator)
{
	Super::ActivateItem(Activator);

	if (AJinCharacter* PlayerCharacter = Cast<AJinCharacter>(Activator))
	{
		PlayerCharacter->ActivateSlowItem();
	}
	DestroyItem();
}