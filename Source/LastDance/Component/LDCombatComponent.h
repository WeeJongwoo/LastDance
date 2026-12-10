// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Types/LDCombatTypes.h"
#include "LDCombatComponent.generated.h"

class UAnimSequenceBase;

DECLARE_DELEGATE_OneParam(FOnAttackHitDelegate, const FHitResult&);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class LASTDANCE_API ULDCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	ULDCombatComponent();

	// 공격 트레이스 시작/종료
	void BeginAttackTrace(const UAnimSequenceBase* Animation);
	void EndAttackTrace(const UAnimSequenceBase* Animation);

	// AnimNotify에서 호출: 샘플 배열로 트레이스 실행
	void ExecuteAttackTraceSamples(const UAnimSequenceBase* Animation, const TArray<FAttackTraceSample>& Samples, const FAttackTraceParams& Params, ETraceChannelType Channel);

	void PerformAttackTrace(const FVector& Start, const FVector& End, ETraceChannelType Channel, const FAttackTraceParams& Params);

	virtual void InitializeComponent() override;

	FOnAttackHitDelegate OnAttackHitDelegate;

private:
	// 단일 충돌 검사 수행 (타입에 따라 Line/Sphere/Box)
	void PerformSingleTrace(UWorld* World, const FVector& Start, const FVector& End,
		const FCollisionQueryParams& QueryParams, ETraceChannelType TraceChannel , const FAttackTraceParams& Params,
		TArray<FHitResult>& OutHits);

	// 검의 면적을 고려한 Sweep (대각선 포함)
	void PerformBladeSurfaceSweep(UWorld* World,
		const FAttackTraceSample& Prev, const FAttackTraceSample& Current,
		const FCollisionQueryParams& QueryParams, const FAttackTraceParams& Params, ETraceChannelType Channel, TArray<FHitResult>& OutResult);

	//클라이언트에서 히트 검사 호출
	void ProcessHits(const TArray<FHitResult>& HitResults);

	UFUNCTION(Server, Reliable)
	void ServerRPC_ProcessHit(const TArray<FHitResult>& HitResults, int32 ActionIndex);

	UFUNCTION(Server, Reliable)
	void ServerRPC_AttackTraceStart();

	UFUNCTION(Server, Reliable)
	void ServerRPC_AttackTraceEnd();

	ECollisionChannel GetCollisionChannel(ETraceChannelType Channel) const;

protected:

	// 이미 히트한 액터 (중복 방지)
	TSet<AActor*> HitActors;

	bool bAttackTraceActive = false;

	// 현재 트레이스가 속한 콤보 액션 인덱스
	int32 TraceActionIndex = INDEX_NONE;
	// 현재 트레이스를 시작한 몽타주. 비교 용도로만 쓰고 역참조하지 않음
	const UAnimSequenceBase* TraceAnimation = nullptr;
};
