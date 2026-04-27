// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemSpawnRow.h"
#include "SpawnVolume.generated.h"

class UBoxComponent;

UCLASS()
class SPARTAPROJECT_API ASpawnVolume : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASpawnVolume();
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Spawning")
	USceneComponent* Scene;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Spawning")
	UBoxComponent* SpawningBox;
	// 데이터 테이블 가져오기
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawning")
	UDataTable* ItemDataTable;

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	AActor* SpawnRandomItem(); // 랜덤으로 아이템 스폰

	// 확률에 따라 아이템 선택
	FItemSpawnRow* GetRandomItemRow() const; // 아이템 랜덤 뽑기
	AActor* SpawnItem(TSubclassOf<AActor> ItemClass); // TSubclassof<T>는 T 클래스의 하위 클래스가 아니면 오류를 발생시킨다.
	FVector GetRandomPointInVolume() const;
};
