// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseItem.h"
#include "Components/SphereComponent.h" // SphereComponent 포함
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystemComponent.h"

// Sets default values
ABaseItem::ABaseItem()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Scene = CreateDefaultSubobject<USceneComponent>(TEXT("Scene"));
	SetRootComponent(Scene); // Scene이 항상 루트 컴포넌트여야한다.

	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	Collision->SetCollisionProfileName(TEXT("OverlapAllDynamic")); // 콜리전 프리셋 설정
	Collision->SetupAttachment(Scene); // 콜리전 컴포넌트 붙이기

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(Collision); // 콜리전에 스태틱 메시 붙이기

	// 오버랩 이벤트 델리게이트에 이벤트 바인딩
	Collision->OnComponentBeginOverlap.AddDynamic(this, &ABaseItem::OnItemOverlap); // 이 객체(this)의 OnItemOverlap 함수를 바인딩한다는 뜻
	Collision->OnComponentEndOverlap.AddDynamic(this, &ABaseItem::OnItemEndOverlap);
	

}

void ABaseItem::OnItemOverlap(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
	)
{
	if (OtherActor && OtherActor->ActorHasTag("Player")) // OtherActor가 null이 아니고 플레이어 태그가 붙어있을 때 실행
	{
		// GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, FString::Printf(TEXT("Overlap"))); // 인자는 메시지 ID(-1 넣으면 그때그때 생성), 출력시간, 색깔, 메시지
		ActivateItem(OtherActor);
	}
}

void ABaseItem::OnItemEndOverlap(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex
)
{
}

void ABaseItem::ActivateItem(AActor* Activator)
{
	UParticleSystemComponent* Particle = nullptr;

	// 파티클과 사운드 재생
	if (PickupParticle)
	{
		Particle = UGameplayStatics::SpawnEmitterAtLocation( // 파티클 생성
			GetWorld(), // 파티클을 생성할 월드
			PickupParticle, // 파티클 에셋
			GetActorLocation(), // 파티클 생성 위치
			GetActorRotation(), // 파티클 생성 시 각도
			true // 파티클 효과가 끝나면 메모리에서 자동제거
		);
	}

	if (PickupSound)
	{
		UGameplayStatics::PlaySoundAtLocation( // 사운드 재생
			GetWorld(), // 사운드를 생성할 월드
			PickupSound,	// 사운드 에셋
			GetActorLocation()	// 사운드 재생 위치
		);
	}

	// 파티클은 2초 뒤에 사라진다.
	if (Particle)
	{
		TWeakObjectPtr<UParticleSystemComponent> WeakParticle = Particle; // 레벨 종료시 충돌을 막기 위해 
		FTimerHandle DestoryParticleTimerHandle;
		GetWorld()->GetTimerManager().SetTimer(
			DestoryParticleTimerHandle,
			[WeakParticle]() {
				if (WeakParticle.IsValid())
				{
					WeakParticle->DestroyComponent(); }
				},
			2.0f,
			false
		);
	}
}

FName ABaseItem::GetItemType() const
{
	return ItemType;
}

void ABaseItem::DestroyItem()
{
	Destroy();
}



// Called every frame
void ABaseItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

