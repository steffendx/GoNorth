#pragma once
#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GoNorthImporter.generated.h"

/**
 * Imports GoNorth JSON exports (produced by GoNorth's JsonExporter) into
 * UGoNorthObjectDataAsset assets. Works on NPC, item, and skill exports.
 */
UCLASS()
class GONORTHIMPORTEREDITOR_API UGoNorthImporter : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	/** Import one GoNorth JSON file. Returns the created asset paths. */
	UFUNCTION(BlueprintCallable, Category = "GoNorth")
	static TArray<FString> ImportGoNorthFile(const FString& FilePath, const FString& DestinationPath);

	/** Import every *.json file in a directory. Returns the created asset paths. */
	UFUNCTION(BlueprintCallable, Category = "GoNorth")
	static TArray<FString> ImportGoNorthDirectory(const FString& DirectoryPath, const FString& DestinationPath);
};
