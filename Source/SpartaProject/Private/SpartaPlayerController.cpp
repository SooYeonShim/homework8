#include "SpartaPlayerController.h"
#include "SpartaGameState.h"
#include "SpartaGameInstance.h"
#include "EnhancedInputSubsystems.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

ASpartaPlayerController::ASpartaPlayerController()
	: InputMappingContext(nullptr),
	MoveAction(nullptr),
	JumpAction(nullptr),
	LookAction(nullptr),
	SprintAction(nullptr),
	HUDWidgetClass(nullptr),
	HUDWidgetInstance(nullptr),
	MainMenuWidgetClass(nullptr),
	MainMenuWidgetInstance(nullptr),
	EffectWidgetClass(nullptr),
	EffectWidgetInstance(nullptr)
{
}

void ASpartaPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// 입력 매핑 설정
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (InputMappingContext)
			{
				Subsystem->AddMappingContext(InputMappingContext, 0);
			}
		}
	}

	// 일시정지 해제
	SetPause(false);

	// 맵 이름에 따른 분기
	FString CurrentMapName = GetWorld()->GetMapName();

	if (CurrentMapName.Contains("MenuLevel"))
	{
		// 메뉴 맵일 때
		ShowMainMenu(false);
	}
	else
	{
		// 게임 플레이 맵일 때

		// 마우스 커서 숨기고 게임 입력 모드로 변경
		bShowMouseCursor = false;
		SetInputMode(FInputModeGameOnly());

		// GameState를 가져와서 게임 시작
		ASpartaGameState* SpartaGameState = GetWorld() ? GetWorld()->GetGameState<ASpartaGameState>() : nullptr;
		if (SpartaGameState)
		{
			// 여기서 HUD 생성과 타이머가 동시에 시작
			SpartaGameState->StartLevel();
		}
	}
}

void ASpartaPlayerController::ExitGame()
{
	// 게임 종료
	UKismetSystemLibrary::QuitGame(GetWorld(), this, EQuitPreference::Quit, false);
}

void ASpartaPlayerController::ShowMainMenu(bool bIsRestart)
{

	// 이미 띄워져 있는 위젯들이 있으면 삭제
	if (HUDWidgetInstance)
	{
		HUDWidgetInstance->RemoveFromParent();
		HUDWidgetInstance = nullptr;
	}
	if (MainMenuWidgetInstance)
	{
		MainMenuWidgetInstance->RemoveFromParent();
		MainMenuWidgetInstance = nullptr;
	}

	if (MainMenuWidgetClass)
	{
		MainMenuWidgetInstance = CreateWidget<UUserWidget>(this, MainMenuWidgetClass);
		if (MainMenuWidgetInstance)
		{
			MainMenuWidgetInstance->AddToViewport(); // 메뉴를 뷰포트에 띄우기
			bShowMouseCursor = true; // 마우스 커서 보이기
			SetInputMode(FInputModeUIOnly()); // UI 인풋만 받기
		}

		if (UTextBlock* ButtonText = Cast<UTextBlock>(MainMenuWidgetInstance->GetWidgetFromName(TEXT("StartButtonText"))))
		{
			// 시작과 재시작 구분
			if (bIsRestart)
			{
				ButtonText->SetText(FText::FromString(TEXT("Restart")));
			}
			else
			{
				ButtonText->SetText(FText::FromString(TEXT("Start")));
			}
		}

		if (UWidget* TitleImage = MainMenuWidgetInstance->GetWidgetFromName(TEXT("Title")))
		{
			if (bIsRestart)
			{
				// 게임 오버(재시작) 상황이면 타이틀을 숨김
				TitleImage->SetVisibility(ESlateVisibility::Collapsed);
			}
			else
			{
				// 처음 시작 상황이면 타이틀을 보여줌
				TitleImage->SetVisibility(ESlateVisibility::Visible);
			}
		}

		if (bIsRestart)
		{
			UFunction* PlayAnimFunc = MainMenuWidgetInstance->FindFunction(FName("PlayGameOverAnim")); // PlayGameOverAnim이라는 이름을 가진 함수 찾아서 저장
			if (PlayAnimFunc)
			{
				MainMenuWidgetInstance->ProcessEvent(PlayAnimFunc, nullptr); // 인자가 없는 함수일 경우에는 nullptr 붙이고 ProcessEvent로 실행한다.
				if (UTextBlock* TotalScoreText = Cast<UTextBlock>(MainMenuWidgetInstance->GetWidgetFromName("TotalScoreText")))
				{
					if (USpartaGameInstance* SpartaGameInstance = Cast <USpartaGameInstance>(UGameplayStatics::GetGameInstance(this)))
					{
						TotalScoreText->SetText(FText::FromString(FString::Printf(TEXT("Total Score: %d"), SpartaGameInstance->TotalScore)));
					}
				}
			}
		}
	}
}

void ASpartaPlayerController::StartGame()
{
	// 시작시 인스턴스 초기화
	if (USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		SpartaGameInstance->CurrentLevelIndex = 0;
		SpartaGameInstance->TotalScore = 0;
	}

	UGameplayStatics::OpenLevel(GetWorld(), FName("BasicLevel")); // 월드에 FirstLevel 오픈


	SetPause(false);
}

UUserWidget* ASpartaPlayerController::GetHUDWidget() const
{
	return HUDWidgetInstance;
}

void ASpartaPlayerController::ShowGameHUD()
{
	// 이미 띄워져 있는 위젯들이 있으면 삭제
	if (HUDWidgetInstance)
	{
		HUDWidgetInstance->RemoveFromParent();
		HUDWidgetInstance = nullptr;
	}
	if (MainMenuWidgetInstance)
	{
		MainMenuWidgetInstance->RemoveFromParent();
		MainMenuWidgetInstance = nullptr;
	}

	if (HUDWidgetClass)
	{
		HUDWidgetInstance = CreateWidget<UUserWidget>(this, HUDWidgetClass);
		if (HUDWidgetInstance)
		{
			HUDWidgetInstance->AddToViewport(); // 메뉴를 뷰포트에 띄우기
			bShowMouseCursor = false; // 마우스 커서 보이기
			SetInputMode(FInputModeGameOnly()); // UI 인풋만 받기
		}
		
		// SpartaGameState에서 UpdateHUD
		ASpartaGameState* SpartaGameState = GetWorld() ? GetWorld()->GetGameState<ASpartaGameState>() : nullptr; // 안전 처리 코드
		if (SpartaGameState)
		{
			SpartaGameState->UpdateHUD();
		}
	}
}

void ASpartaPlayerController::ShowFadeInEffect()
{
	if (EffectWidgetClass)
	{
		EffectWidgetInstance = CreateWidget<UUserWidget>(this, EffectWidgetClass);
		if (EffectWidgetInstance)
		{
			EffectWidgetInstance->AddToViewport(100);
			//UFunction* PlayFadeInEffect = EffectWidgetInstance->FindFunction(FName("PlayFadeInEffect"));
			//if (PlayFadeInEffect)
			//{
			//	EffectWidgetInstance->ProcessEvent(PlayFadeInEffect, nullptr); // 인자가 없는 함수일 경우에는 nullptr 붙이고 ProcessEvent로 실행한다.
			//}

		}

	}
}



