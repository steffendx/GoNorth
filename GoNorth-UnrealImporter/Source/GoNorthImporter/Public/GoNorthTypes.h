#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GoNorthTypes.generated.h"

/** A single GoNorth flex-field (name / value / type). */
USTRUCT(BlueprintType)
struct FGoNorthFlexField
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString Id;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString Name;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString Value;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") int32 FieldType = 0;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString AdditionalConfiguration;
};

/** A node in a GoNorth dialog graph (text, choice, action, condition, reference). */
USTRUCT(BlueprintType)
struct FGoNorthDialogNode
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString Id;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString Kind; // PlayerText | NpcText | Choice | Action | Condition | Reference
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString Text;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") TArray<FString> Lines;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString ActionData;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString ActionRelatedToObjectType;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString ActionRelatedToObjectId;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") float X = 0.0f;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") float Y = 0.0f;
};

/** A directed link between two dialog nodes. */
USTRUCT(BlueprintType)
struct FGoNorthDialogLink
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString SourceNodeId;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString SourceNodePort;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString TargetNodeId;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString TargetNodePort;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString Label;
};

/** A state in a GoNorth state machine. */
USTRUCT(BlueprintType)
struct FGoNorthState
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString Id;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString Name;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString Description;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString ScriptName;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString ScriptCode;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") int32 ScriptType = 0;
};

/** A transition between two state-machine states. */
USTRUCT(BlueprintType)
struct FGoNorthTransition
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString SourceNodeId;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString TargetNodeId;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString Label;
};

/**
 * Runtime DataAsset holding one GoNorth export: an NPC, item, or skill,
 * including its flex fields, dialog graph, and state machine.
 */
UCLASS(BlueprintType)
class GONORTHIMPORTER_API UGoNorthObjectDataAsset : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString GoNorthId;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString GoNorthName;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString GoNorthProjectId;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") FString GoNorthTemplateId;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") TArray<FString> GoNorthTags;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") TArray<FGoNorthFlexField> GoNorthFields;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") bool IsPlayerNpc = false;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") TArray<FGoNorthDialogNode> GoNorthDialogNodes;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") TArray<FGoNorthDialogLink> GoNorthDialogLinks;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") TArray<FGoNorthState> GoNorthStates;
	UPROPERTY(BlueprintReadOnly, Category = "GoNorth") TArray<FGoNorthTransition> GoNorthTransitions;
};
