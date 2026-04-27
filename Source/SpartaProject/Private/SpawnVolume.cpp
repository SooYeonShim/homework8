// Fill out your copyright notice in the Description page of Project Settings.


#include "SpawnVolume.h"
#include "Components/BoxComponent.h"

// Sets default values
ASpawnVolume::ASpawnVolume()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Scene = CreateDefaultSubobject<USceneComponent>(TEXT("Scene"));
	SetRootComponent(Scene);

	SpawningBox = CreateDefaultSubobject<UBoxComponent>(TEXT("SpawningBox"));
	SpawningBox->SetupAttachment(Scene);

	ItemDataTable = nullptr;

}

FVector ASpawnVolume::GetRandomPointInVolume() const
{
	FVector BoxExtent = SpawningBox->GetScaledBoxExtent(); // 스케일이 적용된 박스 컴포넌트의 절반 길이(중심부터 중심 끝까지의 거리)를 반환한다.
	FVector BoxOrigin = SpawningBox->GetComponentLocation(); // 컴포넌트가 위치한 중심값

	return BoxOrigin + FVector(
		FMath::FRandRange(-BoxExtent.X, BoxExtent.X), // 왼쪽 반부터 오른쪽 반까지
		FMath::FRandRange(-BoxExtent.Y, BoxExtent.Y), // 앞쪽 반부터 뒤쪽 반까지
		 1
		// FMath::FRandRange(-BoxExtent.Z, BoxExtent.Z)
	);
}

AActor* ASpawnVolume::SpawnRandomItem()
{
	if (FItemSpawnRow* SelectedRow = GetRandomItemRow()) // 랜덤 아이템 뽑기
	{
		if (UClass* ActualClass = SelectedRow->ItemClass.Get()) // 구조체 포인터에서 가져오는 데이터는 열 이름.Get()으로 가져온다. 반환형은 TSoftClassPtr이고 UClass로 받아진다.
		{
			return SpawnItem(ActualClass);
		}
	}

	return nullptr;
}

FItemSpawnRow* ASpawnVolume::GetRandomItemRow() const
{
	if (!ItemDataTable) return nullptr; // 아이템 데이터 데이블이 유효하지않으면 nullptr 반환

	TArray<FItemSpawnRow*> AllRows; // 아이템을 담을 배열 선언
	static const FString ContextString(TEXT("ItemSpawnContext")); // 데이터 테이블에서 행을 가져올 때 디버깅 정보 저장
	ItemDataTable->GetAllRows(ContextString, AllRows); // 데이터 테이블의 모든 데이터를 배열 변수에 저장

	if (AllRows.IsEmpty())
	{
		return nullptr; // 데이터가 비어있으면 nullptr 반환
	}

	float TotalChance = 0.0f;
	for (const FItemSpawnRow* Row : AllRows)
	{
		if (Row) // 유효값 확인
		{
			TotalChance += Row->Spawnchance; // 누적값
		}
	}
	const float RandValue = FMath::FRandRange(0.0f, TotalChance); // 총 확률 사이에서 선택된 값
	float AccumulateChance = 0.0f; // 누적 확률 초기화

	for (FItemSpawnRow* Row : AllRows) 
	{
		AccumulateChance += Row->Spawnchance;
		if (RandValue <= AccumulateChance) 
		{
			return Row;
		}
	}

	return nullptr;
}

AActor* ASpawnVolume::SpawnItem(TSubclassOf<AActor> ItemClass)
{
	if (!ItemClass) return nullptr;

	AActor* SpawnedActor = GetWorld()->SpawnActor<AActor>(
		ItemClass,
		GetRandomPointInVolume(),
		FRotator::ZeroRotator
	);

	return SpawnedActor;

}
