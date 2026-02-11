#pragma once

UENUM(BlueprintType)
enum class ECharacterState : uint8
{
	ECS_Unequipped UMETA(DisplayName = "Unequipped"),
	ECS_Equipped UMETA(DisplayName = "Equipped")
};

UENUM(BlueprintType)
enum class ECharacterAction : uint8
{
	ECA_Unoccupied UMETA(DisplayName = "Unoccupied"),
	ECA_Attacking UMETA(DisplayName = "Attacking"),
	ECA_Equipping UMETA(DisplayName = "Equipping"),
	ECA_Sliding UMETA(DisplayName = "Sliding"),
	ECA_Stagger UMETA(DisplayName = "Stagger")
};

UENUM(BlueprintType)
enum class ECharacterAlive : uint8
{
	ECA_Alive UMETA(DisplayName = "Alive"),
	ECA_Dead UMETA(DisplayName = "Dead")
};

UENUM(BlueprintType)
enum class EEnemyState : uint8
{
	EES_Patrolling UMETA(DisplayName = "Patrolling"),
	EES_Chasing UMETA(DisplayName = "Chasing"),
	EES_Attacking UMETA(DisplayName = "Attacking"),
	EES_Engaged UMETA(DisplayName = "Engaged"),
	EES_Unoccupied UMETA(DisplayName = "Unoccupied")
};