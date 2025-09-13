// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Data/AttributeInfo.h"

FAuraAttributeInfo UAttributeInfo::FindAttributeInfoForTag(const FGameplayTag AttributeTag, bool bLogNotFound)
{
	// TODO: 在此处插入 return 语句
	for (const FAuraAttributeInfo Info : AttributeInformation) {
		if (Info.AttributeTag.MatchesTagExact(AttributeTag))
			return Info;
	}

	if (bLogNotFound) {
		UE_LOG(LogTemp, Error, TEXT("Can't find Info"));
	}

	return FAuraAttributeInfo();
}
