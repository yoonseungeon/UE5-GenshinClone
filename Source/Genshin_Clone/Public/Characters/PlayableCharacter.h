// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/CharacterBase.h"
#include "PlayableCharacter.generated.h"

/**
 * 
 */
UCLASS()
class GENSHIN_CLONE_API APlayableCharacter : public ACharacterBase
{
	GENERATED_BODY()
	
public:
	APlayableCharacter(const FObjectInitializer& ObjectInitializer);

	const FVector& GetMovementInputDirection() const { return MovementInputDirection; }

	class UDashComponent* GetDashComponent() const { return DashComponent.Get(); }

protected:
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	// [점프-18] 실제 착지 사실을 애님 인스턴스에 전달한다.
	virtual void Landed(const FHitResult& Hit) override;

private:
	// Cameras
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UCameraComponent> Camera;

	// Input Action
	UPROPERTY(VisibleAnywhere, Category = "Input")
	TObjectPtr<class UInputAction> MoveInputAction;

	UPROPERTY(VisibleAnywhere, Category = "Input")
	TObjectPtr<class UInputAction> LookInputAction;

	UPROPERTY(VisibleAnywhere, Category = "Input")
	TObjectPtr<class UInputAction> JumpInputAction;

	UPROPERTY(VisibleAnywhere, Category = "Input")
	TObjectPtr<class UInputAction> DashInputAction;

private:
	void Move(const struct FInputActionValue& Value);
	void Look(const struct FInputActionValue& Value);

	// [지상이동-04] 우클릭 시작 요청과 유지 입력 해제를 전달한다.
	void RequestDash();
	void UpdateSprintHold(const struct FInputActionInstance& InputActionInstance);
	void ReleaseSprintInput();
	void ClearMovementInputDirection();

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UDashComponent> DashComponent;

	// 카메라 기준 이동 입력을 월드 방향으로 변환한 벡터다.
	FVector MovementInputDirection = FVector::ZeroVector;
};
