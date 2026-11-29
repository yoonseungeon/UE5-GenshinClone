// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DashComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class GENSHIN_CLONE_API UDashComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// [지상이동-02] 틱 없이 대시 시작 규칙과 Sprint 유지 입력을 보관한다.
	UDashComponent();

	// [지상이동-06] 지상·재입력·쿨타임 조건을 통과한 대시 요청을 승인한다.
	bool TryStartDash(float RestartDelaySeconds);

	int32 GetDashRequestId() const { return DashRequestId; }

	// [스프린트-02] 승인된 우클릭의 유지 시간으로 Sprint 선택을 확정한다.
	void SelectSprintAfterHold(float InputHeldTime, bool bHasMovementInput);
	void FinishSprintInput();
	void ClearSprintSelection();
	bool IsSprintSelected() const { return bSprintSelected; }

protected:
	// [지상이동-02] 소유 캐릭터와 CharacterMovement의 필수 구성을 한 번 확인한다.
	virtual void BeginPlay() override;

private:
	// 첫 대시 시작 후 두 번째 대시를 인정하는 시간이다.
	UPROPERTY(EditDefaultsOnly, Category = "Dash|Timing", meta = (Units = "s"))
	float SecondDashTimeLimit = 0.8f;

	// 두 번째 대시 승인부터 적용할 쿨타임이다.
	UPROPERTY(EditDefaultsOnly, Category = "Dash|Timing", meta = (Units = "s"))
	float DashCooldown = 1.5f;

	// 승인할 때 증가하며 애님 인스턴스가 새 시작 요청을 구분한다.
	int32 DashRequestId = 0;

	// 연속 대시의 첫 번째 승인 기록이 있다.
	bool bHasFirstDash = false;

	// 두 번째 대시를 인정하는 마지막 게임 시각이다.
	double SecondDashDeadline = 0.0;

	// SprintBS 재시작을 허용하는 게임 시각이다.
	double DashUnlockTime = 0.0;

	// 연속 대시 쿨타임이 끝나는 게임 시각이다.
	double DashCooldownEnd = 0.0;


	// [스프린트-02] Sprint를 선택하기 위한 입력 유지 시간이다.
	UPROPERTY(EditDefaultsOnly, Category = "Dash|Sprint", meta = (Units = "s"))
	float SprintHoldTime = 0.2f;

	// 우클릭을 놓아도 유지할 Sprint 선택이다.
	bool bSprintSelected = false;

	// 이번에 승인된 입력의 홀드 판정이 아직 끝나지 않았다.
	bool bSprintHoldPending = false;
};
