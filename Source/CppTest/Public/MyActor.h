// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyActor.generated.h"

UCLASS()
class CPPTEST_API AMyActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMyActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual void Move(float DeltaTime);
	virtual void Move(double X, double Y, double Z);
	virtual void Turn(float DeltaTime);
	virtual void Turn(double Yaw_);
	virtual void TriggerEvent();

private:
	double Offset;
	double Dist;
	double TotalDist;
	int32 MoveCount;

	void PrintLocation() const;
};
