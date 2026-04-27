// Fill out your copyright notice in the Description page of Project Settings.


#include "MineItem.h"
#include "Kismet/GameplayStatics.h"
#include "Components/SphereComponent.h"
#include "Particles/ParticleSystemComponent.h"

AMineItem::AMineItem()
{
	
	ExplosionDelay = 1.0f; // 폭발 딜레이
	ExplosionRadius = 300.0f; // 폭발 반경 설정
	ExplosionDamage = 35.0f; // 폭발 데미지
	ExplosionCollision = CreateDefaultSubobject<USphereComponent>(TEXT("ExplosionCollision"));
	ExplosionCollision->InitSphereRadius(ExplosionRadius);
	ExplosionCollision->SetCollisionProfileName(TEXT("OverlapAllDynamic")); // 충돌 설정
	ExplosionCollision->SetupAttachment(Scene); // 루트 컴포넌트에 붙여주기

	ItemType = "Mine";
	bHasExploded = false;
}

void AMineItem::ActivateItem(AActor* Activator)
{
	if (bHasExploded) return;

	Super::ActivateItem(Activator);
	// 게임 월드 -> 타이머 매니저
	// 5초 뒤를 계산하는 타이머 핸들러
	GetWorld()->GetTimerManager().SetTimer(ExplosionTimeHandle, this, &AMineItem::Explode, ExplosionDelay, false); // 타이머


	// Explode로 이동
	//TArray<AActor*> OverlappingActors;
	//ExplosionCollision->GetOverlappingActors(OverlappingActors);

	//for (AActor* Actor : OverlappingActors)
	//{
	//	if (Actor && Actor->ActorHasTag("Player")) // 액터인지와 플레이어 태그 확인
	//	{
	//		// 데미지 구현
	//		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, FString::Printf(TEXT("Player damaged %f by MineItem"), ExplosionDamage));
	//	}
	//}

	//DestroyItem();

	bHasExploded = true;
}

void AMineItem::Explode()
{
	UParticleSystemComponent* Particle = nullptr; // 초기화 안 해주면 에러남

	// 폭발 파티클 생성
	if (ExplosionParticle)
	{
		Particle = UGameplayStatics::SpawnEmitterAtLocation( // 월드에 파티클 스폰
			GetWorld(),
			ExplosionParticle,
			GetActorLocation(),
			GetActorRotation(),
			true // true면 파티클의 라이프 사이클 이후 자동으로 사라지지만, Loop 파티클이나 3초 뒤에 사라지는 파티클같은 경우는 조정할 수 없다.
		);
	}

	// 폭발 사운드 생성
	if (ExplosionSound)
	{
		UGameplayStatics::PlaySoundAtLocation(
			GetWorld(),
			ExplosionSound,
			GetActorLocation()
		);
	}

	TArray<AActor*> OverlappingActors;
	ExplosionCollision->GetOverlappingActors(OverlappingActors);

	for (AActor* Actor : OverlappingActors)
	{
		if (Actor && Actor->ActorHasTag("Player")) // 액터인지와 플레이어 태그 확인
		{
			// 데미지 구현
			UGameplayStatics::ApplyDamage(Actor, ExplosionDamage, nullptr, this, UDamageType::StaticClass());
			// GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, FString::Printf(TEXT("Player damaged %d by MineItem"), ExplosionDamage));
		}
	}

	DestroyItem();

	if (Particle)
	{
		TWeakObjectPtr<UParticleSystemComponent> WeakParticle = Particle;
		FTimerHandle DestoryParticleTimerHandle;
		GetWorld()->GetTimerManager().SetTimer(
			DestoryParticleTimerHandle,
			[WeakParticle]() {
				if (WeakParticle.IsValid())
				{
					WeakParticle->DestroyComponent();
				}
			},
			2.0f,
			false
		);
	}
}
