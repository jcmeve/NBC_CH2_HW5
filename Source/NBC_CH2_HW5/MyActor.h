// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyActor.generated.h"

UCLASS()
class NBC_CH2_HW5_API AMyActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMyActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
private:
	FRandomStream RandomStream;
	int CntMove = 0;
	int CntEventCalled = 0;
	int MoveDistance = 0;
	int RemainCnt = 0;
	bool bIsMoving = false;
	bool bIsTurning = false;
	const float MoveTime = 2.0f;
//	UE::Tasks::FPipe Pipe{ UE_SOURCE_LOCATION };
	void MyTurn();
	void MyMove();
	void MyTurnAndMove(int Cnt);
	void TryTurnAndMove();
	void MyMoveEvent();
	DECLARE_EVENT(AMyActor, FOnMove)
	FOnMove OnMove;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
