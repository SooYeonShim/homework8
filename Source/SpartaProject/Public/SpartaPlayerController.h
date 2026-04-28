// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SpartaPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;

/**
 * 
 */
UCLASS()
class SPARTAPROJECT_API ASpartaPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ASpartaPlayerController();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void ExitGame(); // 게임 종료

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void ShowMainMenu(bool bIsRestart); // MainMenu를 불러오는 함수. 시작인지 재시작인지를 인자로 받음.
	UFUNCTION(BlueprintCallable, Category = "Menu")
	void StartGame(); // 게임 시작 또는 재시작을 실행하는 함수

	UFUNCTION(BlueprintPure, Category = "HUD")
	UUserWidget* GetHUDWidget() const; // HUD Getter
	UFUNCTION(BlueprintCallable, Category = "HUD")
	void ShowGameHUD(); // HUD를 불러오는 함수

	UFUNCTION(BlueprintCallable, Category = "Effect")
	void ShowFadeInEffect(); // HUD를 불러오는 함수

	// 캐릭터 이동
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="input")
	UInputMappingContext* InputMappingContext;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "input")
	UInputAction* MoveAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "input")
	UInputAction* JumpAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "input")
	UInputAction* LookAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "input")
	UInputAction* SprintAction;
	
	// Menu
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Menu")
	TSubclassOf<UUserWidget> MainMenuWidgetClass;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Menu")
	UUserWidget* MainMenuWidgetInstance; // 메뉴 인스턴스

	// HUD
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
	TSubclassOf<UUserWidget> HUDWidgetClass;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "HUD")
	UUserWidget* HUDWidgetInstance; // HUD 갱신용 인스턴스

	// Effect
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effect")
	TSubclassOf<UUserWidget> EffectWidgetClass;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Effect")
	UUserWidget* EffectWidgetInstance; // Effect 인스턴스

};
