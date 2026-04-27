// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemSpawnRow.generated.h"

USTRUCT(BlueprintType)
struct FItemSpawnRow : public FTableRowBase // FTableRowBase는 데이터 테이블의 행을 데이터로 사용하겠다는 뜻
{
	GENERATED_BODY()

public:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName ItemName; // 아이템 이름
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AActor> ItemClass; // 아이템 클래스
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Spawnchance; // 스폰 확률

};
