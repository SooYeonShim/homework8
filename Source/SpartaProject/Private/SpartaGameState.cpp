// Fill out your copyright notice in the Description page of Project Settings.


#include "SpartaGameState.h"
#include "SpawnVolume.h"
#include "WaveData.h"
#include "CoinItem.h"
#include "SpartaGameInstance.h"
#include "SpartaPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Components/TextBlock.h"
#include "Blueprint/UserWidget.h"

ASpartaGameState::ASpartaGameState()
{
	// 변수 초기화
	Score = 0;
	SpawnedCoinCount = 0; 
	CollectedCoinCount = 0;
	// LevelDuration = 30.0;
	CurrentLevelIndex = 0;
	CurrentWaveIndex = 0;
	MaxLevels = 3;
}

void ASpartaGameState::BeginPlay()
{	
	Super::BeginPlay();
	// UpdateHUD();
	// StartLevel(); // 레벨 시작
	GetWorldTimerManager().SetTimer(
		HUDUpdateTimerHandle,
		this,
		&ASpartaGameState::UpdateHUD,
		0.1f,
		true
	);
}

int32 ASpartaGameState::GetScore() const
{
	return Score;
}

void ASpartaGameState::AddScore(int32 Amount)
{
	if (UGameInstance* GameInstance = GetGameInstance())
	{
		USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(GameInstance);
		if (SpartaGameInstance)
		{
			SpartaGameInstance->AddToScore(Amount);
		}
	}
	Score += Amount; // 점수 획득
	UpdateHUD();
	UE_LOG(LogTemp, Warning, TEXT("Score: %d"), Score);
}
//void ASpartaGameState::OnLevelTimeUp()
//{
//	EndLevel();
//}


void ASpartaGameState::OnGameOver()
{
	// UpdateHUD();
	// UE_LOG(LogTemp, Warning, TEXT("Game Over!!"));
	// MainMenu UI 열기
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (ASpartaPlayerController* SpartaPlayerController = Cast<ASpartaPlayerController>(PlayerController))
		{
			SpartaPlayerController->SetPause(true); // 일시정지
			SpartaPlayerController->ShowMainMenu(true); // 레벨이 오픈될 때마다 UI는 HUD로 전환
		}

	}
}

void ASpartaGameState::StartLevel()
{
	// -- 규칙 지정 --
	// UI - 게임 시작 버튼
	// 레벨에서 40개의 아이템이 소환이 된다.
	// 코인을 다 얻으면 시간제한 상관없이 다음 레벨로 넘어간다.
	// 한 레벨당 30초의 시간이 주어지며, 타임오버가 되어도 바로 다음 레벨로 넘어갈 수 있다. 
	// 체력이 0이 되면 바로 게임오버가 된다.
	// UI - 게임 종료 이후 재시작을 할 수 있다.

	// 레벨이 시작될 때 동작
	// 1. 페이드 인 효과 호출 (PlayerController를 통해)
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		if (ASpartaPlayerController* SpartaPC = Cast<ASpartaPlayerController>(PC))
		{
			SpartaPC->ShowFadeInEffect(); // Fade In 애니메이션 재생 함수
		}
	}

	// HUD
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (ASpartaPlayerController* SpartaPlayerController = Cast<ASpartaPlayerController>(PlayerController))
		{
			SpartaPlayerController->ShowGameHUD(); // 레벨이 오픈될 때마다 UI는 HUD로 전환
		}
	}

	if (UGameInstance* GameInstance = GetGameInstance())
	{
		USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(GameInstance);
		if (SpartaGameInstance)
		{
			CurrentLevelIndex = SpartaGameInstance->CurrentLevelIndex;
		}
	}

	// 레벨 시작 시 웨이브 인덱스 초기화
	CurrentWaveIndex = 0;

	if (WaveDataTable)
	{
		TArray<FName> AllRowNames = WaveDataTable->GetRowNames();
		MaxWaveIndex = AllRowNames.Num(); // 전체 행 개수를 저장
	}
	
	StartWave(); // 웨이브 시작
	// UE_LOG(LogTemp, Warning, TEXT("Level %d Start! Spawned %d coin."), CurrentLevelIndex + 1, SpawnedCoinCount);
}

void ASpartaGameState::OnCoinCollected()
{
	CollectedCoinCount++;
	UE_LOG(LogTemp, Warning, TEXT("Coin Collected: %d / %d"), CollectedCoinCount, SpawnedCoinCount);

	if (SpawnedCoinCount > 0 && CollectedCoinCount >= SpawnedCoinCount)
	{
		// 현재 웨이브 타이머 끄기
		GetWorldTimerManager().ClearTimer(WaveTimerHandle);

		// 다음 웨이브로 갈지, 레벨을 끝낼지 판단
		CurrentWaveIndex++;

		if (CurrentWaveIndex < MaxWaveIndex)
		{
			// 아직 다음 웨이브가 남아있다면 즉시 다음 웨이브 시작
			StartWave();
		}
		else
		{
			// 모든 웨이브의 코인을 다 먹었다면 레벨 종료
			EndLevel();
		}
	}
}

void ASpartaGameState::UpdateHUD()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (ASpartaPlayerController* SpartaPlayerController = Cast<ASpartaPlayerController>(PlayerController))
		{
			if (UUserWidget* HUDWidget = SpartaPlayerController->GetHUDWidget())
			{
				if (UTextBlock* TimeText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Time"))))
				{
					// 1. 타이머의 남은 시간을 가져오되, 만료 시(-1.0f) 0으로 보정 후 올림 처리
					float RemainingTime = GetWorldTimerManager().GetTimerRemaining(WaveTimerHandle);
					int32 CeilTime = FMath::CeilToInt(FMath::Max(RemainingTime, 0.0f));

					// 2. 위젯의 텍스트를 한 번만 세팅
					TimeText->SetText(FText::FromString(FString::Printf(TEXT("Time: %d"), CeilTime)));

					// 3. 남은 시간에 따른 색상 변경 (CeilTime이 10 이하일 때)
					if (CeilTime <= 10)
					{
						TimeText->SetColorAndOpacity(FSlateColor(FLinearColor::Red));
					}
					else
					{
						TimeText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
					}
				}
				if (UTextBlock* ScoreText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Score"))))
				{
					if (UGameInstance* GameInstance = GetGameInstance())
					{
						USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(GameInstance);
						if (SpartaGameInstance)
						{
							ScoreText->SetText(FText::FromString(FString::Printf(TEXT("Score: %d"), SpartaGameInstance->TotalScore)));
						}
					}
				}
				if (UTextBlock* LevelText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Level"))))
				{
					// Level 정보와 Wave 정보를 함께 표시
					LevelText->SetText(FText::FromString(FString::Printf(
						TEXT("Level: %d  Wave: %d"),
						CurrentLevelIndex + 1,
						CurrentWaveIndex + 1
					)));
				}
				if (UTextBlock* CoinText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("CoinCount"))))
				{
					// Level 정보와 Wave 정보를 함께 표시
					CoinText->SetText(FText::FromString(FString::Printf(
						TEXT("Coin: %d / %d"),
						CollectedCoinCount,
						SpawnedCoinCount
					)));
				}
			}
		}
	}
}

void ASpartaGameState::EndLevel()
{
	GetWorldTimerManager().ClearTimer(WaveTimerHandle);
	CurrentLevelIndex++;
	if (UGameInstance* GameInstance = GetGameInstance())
	{
		USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(GameInstance);
		if (SpartaGameInstance)
		{
			// AddScore(Score);
			SpartaGameInstance->CurrentLevelIndex = CurrentLevelIndex;
		}
	}
	if (CurrentLevelIndex >= MaxLevels)
	{
		OnGameOver();
		return;
	}
	if (LevelMapNames.IsValidIndex(CurrentLevelIndex))
	{
		UGameplayStatics::OpenLevel(GetWorld(), LevelMapNames[CurrentLevelIndex]); // 다음 레벨 열기 / 다음 레벨이 열리면 GameState도 새로 생성됨
	}
	else
	{
		OnGameOver();
	}
}


void ASpartaGameState::StartWave()
{
	if (!WaveDataTable) return;

	ClearExistingItems(); // 이전 웨이브 아이템 지우기

	// 현재 웨이브 데이터 가져오기
	FName RowName = FName(*FString::Printf(TEXT("Wave%d"), CurrentWaveIndex + 1));
	FWaveData* WaveData = WaveDataTable->FindRow<FWaveData>(RowName, TEXT("WaveStartContext"));

	
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Wave %d 시작!"), CurrentWaveIndex + 1)); // 웨이브 시작 알림
	
	if (WaveData)
	{
		UE_LOG(LogTemp, Warning, TEXT("데이터 로드 성공! 행 이름: %s, 스폰 개수: %d"),
			*RowName.ToString(), WaveData->TotalItemSpawnCount);
		
		// 코인 개수 초기화
		SpawnedCoinCount = 0;
		CollectedCoinCount = 0;

		// 아이템 스폰
		TArray<AActor*> FoundVolumes; // 스폰 볼륨 배열
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASpawnVolume::StaticClass(), FoundVolumes); // 월드에서 ASpawnVolume을 모두 찾아 FoundVolumes에 담기

		const int32 ItemToSpawn = WaveData->TotalItemSpawnCount; // 데이터 테이블의 TotalItemSpawnCount 가져오기

		for (int32 i = 0; i < ItemToSpawn; i++) // 스폰할 아이템 개수만큼 스폰
		{
			if (FoundVolumes.Num() > 0)
			{
				ASpawnVolume* SpawnVolume = Cast<ASpawnVolume>(FoundVolumes[0]);
				if (SpawnVolume)
				{
					// 
					AActor* SpawnedActor = SpawnVolume->SpawnRandomItem();
					// 코인이 스폰되었으면 스폰된 코인 개수 추가
					if (SpawnedActor && SpawnedActor->IsA(ACoinItem::StaticClass()))
					{
						SpawnedCoinCount++;
					}
				}
			}
		}

		// 데이터 테이블에서 시간 가져와서 적용
		// LevelDuration = WaveData->WaveDuration;
		GetWorldTimerManager().SetTimer(
			WaveTimerHandle,
			this,
			&ASpartaGameState::OnWaveTimeUp, // OnLevelTimeUp 대신 새로운 함수 호출 권장
			WaveData->WaveDuration,
			false
		);
	}

}

void ASpartaGameState::OnWaveTimeUp()
{
	CurrentWaveIndex++;

	// 한 레벨당 웨이브가 3개라고 가정 (또는 데이터 테이블 행 개수로 체크)
	if (CurrentWaveIndex < MaxWaveIndex)
	{
		StartWave(); // 다음 웨이브 시작
	}
	else
	{
		EndLevel(); // 모든 웨이브 종료 시 레벨 종료 (다음 레벨 이동)
	}
}

void ASpartaGameState::ClearExistingItems()
{
	if (!WaveDataTable) return;
	// 이전 웨이브 아이템 청소
	TArray<AActor*> OldItems;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ABaseItem::StaticClass(), OldItems);
	for (AActor* Item : OldItems)
	{
		if (Item)
		{
			Item->Destroy();
		}
	}
}

