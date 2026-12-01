#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Animation/PlayableLocomotionTypes.h"
#include "PlayableAnimInstance.generated.h"

UCLASS()
class GENSHIN_CLONE_API UPlayableAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	UPlayableAnimInstance();

public:
	// [지상이동-05] SprintBS의 재입력 허용 시각으로 대시 시작 승인을 요청한다.
	void RequestSprintStart();

	// [지상이동-08] 아직 SprintStart에 반영하지 않은 승인 요청을 확인한다.
	UFUNCTION(BlueprintPure, Category = "Animation|Locomotion", meta = (BlueprintThreadSafe))
	bool HasNewDashRequest() const;

	// [지상이동-09] 각 상태 진입에서 해당 상태의 원본과 미러 선택만 확정한다.
	UFUNCTION(BlueprintCallable, Category = "Animation|Locomotion", meta = (BlueprintThreadSafe))
	void SelectRunCycleClip();

	UFUNCTION(BlueprintCallable, Category = "Animation|Locomotion", meta = (BlueprintThreadSafe))
	void SelectRunStopClip();

	UFUNCTION(BlueprintCallable, Category = "Animation|Locomotion", meta = (BlueprintThreadSafe))
	void SelectSprintBSClip();

	UFUNCTION(BlueprintCallable, Category = "Animation|Locomotion", meta = (BlueprintThreadSafe))
	void SelectSprintCycleClip();

	UFUNCTION(BlueprintCallable, Category = "Animation|Locomotion", meta = (BlueprintThreadSafe))
	void SelectSprintToRunClip();

	UFUNCTION(BlueprintCallable, Category = "Animation|Locomotion", meta = (BlueprintThreadSafe))
	void SelectSprintStopClip();

	// [점프-18] Jump 진입 전에 출발 상태에 맞는 클립을 선택한다.
	UFUNCTION(BlueprintCallable, Category = "Animation|Locomotion", meta = (BlueprintThreadSafe))
	void SelectJumpFromGrounded();

	UFUNCTION(BlueprintCallable, Category = "Animation|Locomotion", meta = (BlueprintThreadSafe))
	void SelectJumpFromLanding();

	// [점프-10] 착지 상태 진입 시 이동·Sprint 유지 입력으로 클립을 선택한다.
	UFUNCTION(BlueprintCallable, Category = "Animation|Locomotion", meta = (BlueprintThreadSafe))
	void SelectLandingClip();

	// [점프-13] DropDown 이후의 착지는 원본으로 예약한다.
	UFUNCTION(BlueprintCallable, Category = "Animation|Locomotion", meta = (BlueprintThreadSafe))
	void PrepareLandingAfterDropDown();

	// [점프-18] Jump·DropDown에서 발생한 착지를 기록한다.
	void RecordLandingEvent();

protected:
	// [지상이동-02] 그래프 초기화 전에 RunCycle의 일반 출발 위치를 초기화한다.
	virtual void NativeInitializeAnimation() override;
	virtual void NativeBeginPlay() override;
	virtual void NativeUpdateAnimation(float DeltaTime) override;

protected:
	// 매 업데이트에서 갱신하는 입력과 지상 여부다.
	UPROPERTY(BlueprintReadOnly, Category = "Animation|Locomotion")
	bool bHasMovementInput = false;

	UPROPERTY(BlueprintReadOnly, Category = "Animation|Locomotion")
	bool bIsMovingOnGround = false;

	// [점프-18] 아직 Landing 진입에 반영하지 않은 착지 기록이다.
	UPROPERTY(Transient, BlueprintReadOnly, Category = "Animation|Locomotion")
	bool bHasPendingLanding = false;

	// [스프린트-02] 대시 이후 Sprint를 유지하기로 선택했는지 나타낸다.
	UPROPERTY(BlueprintReadOnly, Category = "Animation|Locomotion")
	bool bSprintSelected = false;

	// 각 상태의 Bool 블렌드에서 해당 필드만 읽는다. 참이면 미러 클립이다.
	UPROPERTY(Transient, BlueprintReadOnly, Category = "Animation|Locomotion")
	FLocomotionVariants SelectedVariants;

	// 각 상태의 원본과 미러 Player가 같은 시작 위치를 읽는다.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation|Locomotion")
	FLocomotionStartTimes StartTimes;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation|Timing", meta = (Units = "s"))
	float RunCycleAfterSprintToRunStartTime = 31.0f / 60.0f - 0.1f;

	// [점프-14] Run·Sprint 착지 이후 RunCycle의 시작 시각이다.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation|Timing", meta = (Units = "s"))
	float RunCycleAfterRunLandingStartTime = 25.0f / 60.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation|Timing", meta = (Units = "s"))
	float RunCycleAfterSprintLandingStartTime = 2.0f / 60.0f;

	// [점프-15] SprintBS·Sprint 착지 이후 SprintCycle의 시작 시각이다.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation|Timing", meta = (Units = "s"))
	float SprintCycleAfterSprintBSStartTime = 17.0f / 60.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation|Timing", meta = (Units = "s"))
	float SprintCycleAfterSprintLandingStartTime = 22.0f / 60.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation|Timing")
	FLocomotionTransitionTimes TransitionTimes;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation|Timing", meta = (Units = "s"))
	float TransitionBlendTime = 0.1f;

	// [점프-07] AnimGraph에 전달할 루트 점프와 중력 낙하 여부다.
	UPROPERTY(BlueprintReadOnly, Category = "Animation|Locomotion")
	bool bIsRootMotionJumpActive = false;

	UPROPERTY(BlueprintReadOnly, Category = "Animation|Locomotion")
	bool bIsFalling = false;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "Animation|Locomotion")
	EJumpClipType SelectedJumpClipType = EJumpClipType::Standing;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "Animation|Locomotion")
	ELandingClipType SelectedLandingClipType = ELandingClipType::Standing;

private:
	void UpdateMovementVariantPlan(bool bStopIsMirrored);
	bool DoesCurveSelectMirroredClip(FName CurveName) const;

	UPROPERTY(EditDefaultsOnly, Category = "Animation|Curves")
	FName RunStopVariantCurveName = TEXT("RunStopVariant");

	// 다음 RunCycle과 SprintBS 진입에서 고를 원본·미러 선택이다.
	FMovementVariantPlan VariantPlan;

	FDashRequestState DashRequest;

	int32 GroundedMovementMachineIndex = INDEX_NONE;
	int32 LocomotionMachineIndex = INDEX_NONE;

	// [점프-13] 다음 Landing에서 확정할 원본·미러 예약값이다.
	bool bNextLandingIsMirrored = false;
};
