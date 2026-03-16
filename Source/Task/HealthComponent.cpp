// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthComponent.h"
#include "GameFramework/Character.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "Components/ProgressBar.h"


// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	// ...
}


// Called when the game starts
void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	OwnerCharacter = Cast<ACharacter>(GetOwner());
	CurrentHealth = MaxHealth;
}


// Called every frame
void UHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UHealthComponent::GetHealthDamage(float DamageToGet)
{
	CurrentHealth -= DamageToGet;
	if (!CheckIsOwnerAlive()) {
		Die();
	}

		UpdateHealthBar();
		UE_LOG(LogTemp, Warning, TEXT("HealthBar not set. You must set HealthBar in blueprint to see updating health value changing."));
}

void UHealthComponent::Heal(float HealingValue)
{
	if (HealingValue + CurrentHealth >= MaxHealth)
		CurrentHealth = MaxHealth;
	else
		CurrentHealth += HealingValue;

		UpdateHealthBar();
}

void UHealthComponent::UpdateHealthBar()
{
	if (!HealthBar) {
		UE_LOG(LogTemp, Warning, TEXT("HealthBar not set. You must set HealthBar in blueprint to see updating health value changing."));
		return;
	}

	const float Percent = CurrentHealth / MaxHealth;
	HealthBar->SetPercent(Percent);
}

void UHealthComponent::Die()
{
	OwnerCharacter->GetMesh()->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
		// disable the collision capsule to avoid being hit again while dead
	OwnerCharacter->GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// disable character movement
	OwnerCharacter->GetCharacterMovement()->DisableMovement();

	// enable full ragdoll physics
	OwnerCharacter->GetMesh()->SetSimulatePhysics(true);
	HealthBar->SetVisibility(ESlateVisibility::Hidden);
	bIsCharacterAlive = false;
}

bool UHealthComponent::CheckIsOwnerAlive()
{
	if (CurrentHealth > 0)
		return true;
	else
		return false;
}

