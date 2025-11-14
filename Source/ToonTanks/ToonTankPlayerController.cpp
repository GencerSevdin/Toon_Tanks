// Fill out your copyright notice in the Description page of Project Settings.


#include "ToonTankPlayerController.h"
#include "GameFramework/Pawn.h"

void AToonTankPlayerController::SetPlayerEnabledState(bool bPlayerEnabled)
{
	APawn* ControlledPawn =GetPawn();
	if (bPlayerEnabled)
	{
		if (ControlledPawn)
		GetPawn()->EnableInput(this);
		UE_LOG(LogTemp, Warning, TEXT("SetPlayerEnabledState"));
		
	}
	else
	{
		if (ControlledPawn)
		{
			GetPawn()->DisableInput(this);
			UE_LOG(LogTemp, Warning, TEXT("aaa"));
		}
	
		
	}
	bShowMouseCursor = bPlayerEnabled;
}
