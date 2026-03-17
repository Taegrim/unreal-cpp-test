// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor.h"
#include "Engine/Engine.h"

// Sets default values
AMyActor::AMyActor() : Offset(0.0), MoveCount(0),
	Dist(200.0), TotalDist(0.0)
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AMyActor::BeginPlay()
{
	Super::BeginPlay();

	SetActorLocation(FVector(0, 50, 0));

	for (int32 i = 0; i < 10; ++i) {
		TriggerEvent();
	}
	
	if (GEngine) {
		GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, FString::Printf(TEXT("Total Movement Dist : %f"), TotalDist));
		GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, FString::Printf(TEXT("Triggered Event Count : %d"), MoveCount));
	}
}

// Called every frame
void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMyActor::Move(float DeltaTime)
{
	Offset += 30.f * DeltaTime;
	if (Offset >= Dist) {
		Offset = Dist;
	}

	FVector Location = GetActorLocation();
	SetActorLocation(FVector(Location.X, Location.Y + Offset, Location.Z));
}

void AMyActor::Move(double X, double Y, double Z)
{
	FVector CurrentLocation = GetActorLocation();
	FVector TargetLocation = CurrentLocation + FVector(X, Y, Z);
	TotalDist += FVector::Dist(CurrentLocation, TargetLocation);

	SetActorLocation(TargetLocation);
	++MoveCount;

	PrintLocation();
}

void AMyActor::Turn(float DeltaTime)
{
	Turn(GetActorRotation().Yaw + 10.f * DeltaTime);
}

void AMyActor::Turn(double Yaw_)
{
	FRotator CurrentRotation = GetActorRotation();
	CurrentRotation.Yaw = Yaw_;
	SetActorRotation(CurrentRotation);
}

void AMyActor::TriggerEvent()
{
	int32 Val = FMath::RandRange(1, 100);

	if (Val <= 50) {
		double RandX = FMath::FRandRange(-50.0, 50.0);
		double RandY = FMath::FRandRange(-50.0, 50.0);
		double RandZ = FMath::FRandRange(-50.0, 50.0);
		Move(RandX, RandY, RandZ);
	}
	else {
		double RandYaw = FMath::FRandRange(0.0, 180);
		Turn(RandYaw);
	}
}

void AMyActor::PrintLocation() const
{
	if (GEngine) {
		GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Blue, FString::Printf(TEXT("Location : %s, Count : %d"), *GetActorLocation().ToString(), MoveCount));
	}
}

