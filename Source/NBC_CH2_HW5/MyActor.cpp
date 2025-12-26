// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor.h"
#include "Engine/Engine.h"
// Sets default values
AMyActor::AMyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	CntMove = 0;
	CntEventCalled = 0;
	MoveDistance = 0;
}

// Called when the game starts or when spawned
void AMyActor::BeginPlay()
{
	Super::BeginPlay();
	RandomStream.GenerateNewSeed();
	OnMove.AddUObject(this, &ThisClass::MyMoveEvent);
	
	SetActorLocation(FVector(0, 50, 0));
	MyTurnAndMove(10);
	/*
	for (int i = 0; i < 10; ++i) {
		Pipe.Launch(UE_SOURCE_LOCATION, [this] {
			MyTurn(MoveTime);
			//MyMove(MoveEnd);

		});
		
	}
	Pipe.Launch(UE_SOURCE_LOCATION, [this] {
		auto TextToPrint = FText::Format(FTextFormat::FromString("Move Distance : {0} "), MoveDistance);
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Blue, TextToPrint.ToString());
		});
	*/

}

void AMyActor::EndPlay(const EEndPlayReason::Type EndPlayReason) {
	OnMove.Clear();
	//Pipe.WaitUntilEmpty();
}

void AMyActor::MyTurn() {
	double Pitch = RandomStream.FRandRange(0, 360.0f);
	double Yaw = RandomStream.FRandRange(0, 360.0f);
	double Roll = RandomStream.FRandRange(0, 360.0f);
	auto OriginQuat = GetActorRotation().GetDenormalized().Quaternion();
	auto DestQuat =  FRotator{ Pitch, Yaw, Roll }.GetDenormalized().Quaternion();

	FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([this, OriginQuat, DestQuat, Timer=0.0f](float deltaTime) mutable{
		if (!IsValid(this) || !HasActorBegunPlay()) {
			return false;
		}
		Timer += deltaTime;
		
		SetActorRotation(FQuat::Slerp(OriginQuat, DestQuat, Timer / MoveTime));
		if (Timer >= MoveTime) {
			SetActorRotation(DestQuat);
			bIsTurning = false;
			TryTurnAndMove();
			return false;
		}
		return true;
		}));
}

void AMyActor::MyMove() {
	if (RandomStream.RandRange(0, 1)) {
		OnMove.Broadcast();
	}
	double X = RandomStream.FRandRange(-200.0f, 200.0f);
	double Y = RandomStream.FRandRange(-200.0f, 200.0f);
	double Z = RandomStream.FRandRange(0.0f, 200.0f);
	FVector DestLocation = { X,Y,Z };
	MoveDistance += FVector::Dist(GetActorLocation(), DestLocation);

	auto OriginLocation = GetActorLocation();
	FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([this, OriginLocation, DestLocation, Timer = 0.0f](float deltaTime) mutable {
		if (!IsValid(this) || !HasActorBegunPlay()) {
			return false;
		}
		Timer += deltaTime;

		SetActorLocation(FMath::Lerp(OriginLocation, DestLocation, (Timer / MoveTime)));

		if (Timer >= MoveTime) {
			SetActorLocation(DestLocation);
			bIsMoving = false;
			TryTurnAndMove();
			return false;
		}
		return true;
		}));

	auto TextToPrint = FText::Format(FTextFormat::FromString("Move {3} : X : {0}, Y : {1}, Z : {2}, "), X, Y, Z, ++CntMove);
	GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Blue, TextToPrint.ToString());
}

void AMyActor::MyTurnAndMove(int Cnt) {
	if (RemainCnt != 0) {
		return;
	}
	RemainCnt = Cnt;
	TryTurnAndMove();
}

void AMyActor::TryTurnAndMove() {
	if (!bIsMoving && !bIsTurning) {
		if (RemainCnt <= 0) {
			auto TextToPrint = FText::Format(FTextFormat::FromString("Move Distance : {0} , NR Event : {1}"), MoveDistance, CntEventCalled);
			GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Blue, TextToPrint.ToString());
			return;
		}
		--RemainCnt;
		bIsMoving = true;
		bIsTurning = true;
		MyMove();
		MyTurn();
	}

}



void AMyActor::MyMoveEvent() {
	++CntEventCalled;
	GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Blue, TEXT("Event!!!!!!!!!!!!!!!!!!!!!!!!!"));

}

// Called every frame
void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

