// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"
#include "SpartaGameState.generated.h"

/**
 * 
 */
UCLASS()
class SPARTAPROJECT_API ASpartaGameState : public AGameState
{
	GENERATED_BODY()

public:
	ASpartaGameState();

	virtual void BeginPlay() override;

public: // 점수와 코인
	UFUNCTION(BlueprintPure, Category = "Score")
	int32 GetScore() const; // 점수 가져오기
	UFUNCTION(BlueprintCallable, Category = "Scores")
	void AddScore(int32 Amount); // 점수 추가

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Coin")
	int32 SpawnedCoinCount;	// 생성된 코인
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Coin")
	int32 CollectedCoinCount; // 모은 코인
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Score")
	int32 Score; // 점수

public: // 레벨 관리
	UFUNCTION(BlueprintCallable, Category = "Scores")
	void OnGameOver(); // 게임 오버

	void StartLevel(); // 레벨 시작
	void OnCoinCollected(); // 코인 다 모으면 호출
	void UpdateHUD(); // HUD 업데이트
	void EndLevel(); // 레벨 끝

	// void OnLevelTimeUp(); // OnWaveTimeUp으로 대체

	// UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Level")
	// float LevelDuration;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level")
	int32 CurrentLevelIndex; // 현재 레벨
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level")
	int32 MaxLevels; // 레벨 개수
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Level")
	TArray<FName> LevelMapNames; // 레벨 이름


public:	// 웨이브 시작 및 종료
	void StartWave();     // Wave 시작 처리
	void OnWaveTimeUp();  // 기존 OnLevelTimeUp을 대신함
	void ClearExistingItems(); // 남은 아이템 삭제

	// 현재 레벨의 웨이브 설정 데이터 테이블
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave")
	UDataTable* WaveDataTable;
	// 현재 웨이브 인덱스
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wave")
	int32 CurrentWaveIndex;
	
	int32 MaxWaveIndex; // 웨이브 개수
	float CurrentWaveDuration; // 현재 웨이브 정보 저장용

protected: // 레벨 타이머
	FTimerHandle WaveTimerHandle;
	FTimerHandle HUDUpdateTimerHandle;

};
