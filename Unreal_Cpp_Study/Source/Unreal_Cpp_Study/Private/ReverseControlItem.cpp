#include "ReverseControlItem.h"
#include "JinCharacter.h"

AReverseControlItem::AReverseControlItem()
{
	ItemType = "ReverseControlItem";
}

void AReverseControlItem::ActivateItem(AActor* Activator)
{
	Super::ActivateItem(Activator);

	if (AJinCharacter* JinCharacter = Cast<AJinCharacter>(Activator))
	{
		JinCharacter->ActivateReverseControlItem();
	}
	DestroyItem();
}