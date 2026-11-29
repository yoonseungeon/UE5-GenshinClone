// Fill out your copyright notice in the Description page of Project Settings.

#include "Components/DashComponent.h"

#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

// [지상이동-02] 대시 규칙은 요청 시각을 비교하므로 컴포넌트 틱을 켜지 않는다.
UDashComponent::UDashComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

// [지상이동-02] 소유 캐릭터와 CharacterMovement의 필수 구성을 플레이 시작에 확인한다.
void UDashComponent::BeginPlay()
{
	Super::BeginPlay();

	ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner());
	checkf(OwnerCharacter, TEXT("DashComponent는 ACharacter 소유여야 합니다."));
	checkf(OwnerCharacter->GetCharacterMovement(), TEXT("DashComponent에 CharacterMovement가 필요합니다."));
}

// [지상이동-06] 시작 요청을 승인하고 실행 번호·재입력 잠금·연속 대시 이력을 갱신한다.
bool UDashComponent::TryStartDash(float RestartDelaySeconds)
{
	// [스프린트-02] 이번 요청이 거절되면 홀드로 Sprint를 선택할 수 없게 한다.
	bSprintHoldPending = false;

	const double CurrentGameSeconds = GetWorld()->GetTimeSeconds();
	if (CurrentGameSeconds < DashUnlockTime || CurrentGameSeconds < DashCooldownEnd)
		return false;

	ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner());
	UCharacterMovementComponent* CharacterMovement = OwnerCharacter->GetCharacterMovement();
	if (!CharacterMovement->IsMovingOnGround())
		return false;

	// [스프린트-02] 승인된 새 대시는 Sprint 선택을 지우고 홀드 판정을 기다린다.
	bSprintSelected = false;
	bSprintHoldPending = true;

	DashRequestId = (DashRequestId == MAX_int32) ? 1 : DashRequestId + 1;
	DashUnlockTime = CurrentGameSeconds + RestartDelaySeconds;

	const bool bIsSecondDashInChain = bHasFirstDash && CurrentGameSeconds <= SecondDashDeadline;
	if (bIsSecondDashInChain)
	{
		bHasFirstDash = false;
		SecondDashDeadline = 0.0;
		DashCooldownEnd = CurrentGameSeconds + DashCooldown;
	}
	else
	{
		bHasFirstDash = true;
		SecondDashDeadline = CurrentGameSeconds + SecondDashTimeLimit;
	}
	return true;
}

// [스프린트-02] 승인된 입력이 홀드 기준에 도달하면 Sprint 선택을 한 번 확정한다.
void UDashComponent::SelectSprintAfterHold(float InputHeldTime, bool bHasMovementInput)
{
	if (!bSprintHoldPending || InputHeldTime < SprintHoldTime)
		return;

	bSprintHoldPending = false;
	bSprintSelected = bHasMovementInput;
}

// 우클릭 입력이 끝나도 이미 선택한 Sprint는 유지한다.
void UDashComponent::FinishSprintInput()
{
	bSprintHoldPending = false;
}

// 이동 입력 해제나 Sprint 종료 시 선택과 홀드 판정을 함께 끈다.
void UDashComponent::ClearSprintSelection()
{
	bSprintSelected = false;
	bSprintHoldPending = false;
}
