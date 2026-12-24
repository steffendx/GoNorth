#include "GoNorthImporter.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "HAL/PlatformFileManager.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "UObject/SavePackage.h"
#include "HAL/FileManager.h"
#include "GoNorthTypes.h"

namespace
{
	bool GetString(const TSharedPtr<FJsonObject>& Obj, const TCHAR* Key, FString& Out)
	{
		FString Value;
		if (Obj->TryGetStringField(Key, Value)) { Out = Value; return true; }
		return false;
	}
	bool GetBool(const TSharedPtr<FJsonObject>& Obj, const TCHAR* Key, bool& Out)
	{
		return Obj->TryGetBoolField(Key, Out);
	}
	bool GetNumber(const TSharedPtr<FJsonObject>& Obj, const TCHAR* Key, double& Out)
	{
		return Obj->TryGetNumberField(Key, Out);
	}
	bool GetArray(const TSharedPtr<FJsonObject>& Obj, const TCHAR* Key, TArray<TSharedPtr<FJsonValue>>& Out)
	{
		const TArray<TSharedPtr<FJsonValue>>* Found = nullptr;
		if (!Obj->TryGetArrayField(Key, Found) || !Found) { return false; }
		Out = *Found;
		return true;
	}
	FString Sanitize(const FString& Name)
	{
		FString Safe = Name;
		for (TCHAR& C : Safe)
		{
			if (!FChar::IsAlnum(C) && C != TEXT('_')) { C = TEXT('_'); }
		}
		if (Safe.IsEmpty()) { Safe = TEXT("GoNorthObject"); }
		return Safe;
	}
	FGoNorthDialogNode MakeNode(const TSharedPtr<FJsonObject>& Obj, const FString& Kind)
	{
		FGoNorthDialogNode Node;
		Node.Kind = Kind;
		GetString(Obj, TEXT("Id"), Node.Id);
		GetString(Obj, TEXT("Text"), Node.Text);
		GetString(Obj, TEXT("ActionData"), Node.ActionData);
		GetString(Obj, TEXT("ActionRelatedToObjectType"), Node.ActionRelatedToObjectType);
		GetString(Obj, TEXT("ActionRelatedToObjectId"), Node.ActionRelatedToObjectId);
		double X = 0.0, Y = 0.0;
		GetNumber(Obj, TEXT("X"), X); GetNumber(Obj, TEXT("Y"), Y);
		Node.X = (float)X; Node.Y = (float)Y;
		TArray<TSharedPtr<FJsonValue>> Choices;
		if (GetArray(Obj, TEXT("Choices"), Choices))
		{
			for (const TSharedPtr<FJsonValue>& ChoiceValue : Choices)
			{
				if (const TSharedPtr<FJsonObject>* ChoiceObj = nullptr; ChoiceValue->TryGetObject(ChoiceObj) && ChoiceObj)
				{
					FString ChoiceText;
					if (GetString(*ChoiceObj, TEXT("Text"), ChoiceText)) { Node.Lines.Add(ChoiceText); }
				}
			}
		}
		TArray<TSharedPtr<FJsonValue>> Conditions;
		if (GetArray(Obj, TEXT("Conditions"), Conditions))
		{
			for (const TSharedPtr<FJsonValue>& CondValue : Conditions)
			{
				if (const TSharedPtr<FJsonObject>* CondObj = nullptr; CondValue->TryGetObject(CondObj) && CondObj)
				{
					FString Elements;
					if (GetString(*CondObj, TEXT("ConditionElements"), Elements)) { Node.Lines.Add(Elements); }
				}
			}
		}
		return Node;
	}
}

TArray<FString> UGoNorthImporter::ImportGoNorthFile(const FString& FilePath, const FString& DestinationPath)
{
	TArray<FString> CreatedPaths;
	FString JsonText;
	if (!FFileHelper::LoadFileToString(JsonText, *FilePath))
	{
		UE_LOG(LogTemp, Warning, TEXT("GoNorthImporter: cannot read %s"), *FilePath);
		return CreatedPaths;
	}
	TSharedPtr<FJsonObject> Root;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonText);
	if (!FJsonSerializer::Deserialize(Reader, Root) || !Root.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("GoNorthImporter: invalid JSON in %s"), *FilePath);
		return CreatedPaths;
	}

	UGoNorthObjectDataAsset* Asset = NewObject<UGoNorthObjectDataAsset>(GetTransientPackage(), UGoNorthObjectDataAsset::StaticClass());
	FString Name;
	GetString(Root, TEXT("Name"), Name);
	GetString(Root, TEXT("Id"), Asset->GoNorthId);
	GetString(Root, TEXT("ProjectId"), Asset->GoNorthProjectId);
	GetString(Root, TEXT("TemplateId"), Asset->GoNorthTemplateId);
	Asset->GoNorthName = Name;
	bool IsPlayer = false;
	if (GetBool(Root, TEXT("IsPlayerNpc"), IsPlayer)) { Asset->IsPlayerNpc = IsPlayer; }

	TArray<TSharedPtr<FJsonValue>> Fields;
	if (GetArray(Root, TEXT("Fields"), Fields))
	{
		for (const TSharedPtr<FJsonValue>& FieldValue : Fields)
		{
			if (const TSharedPtr<FJsonObject>* FieldObj = nullptr; FieldValue->TryGetObject(FieldObj) && FieldObj)
			{
				FGoNorthFlexField Field;
				GetString(*FieldObj, TEXT("Id"), Field.Id);
				GetString(*FieldObj, TEXT("Name"), Field.Name);
				GetString(*FieldObj, TEXT("Value"), Field.Value);
				GetString(*FieldObj, TEXT("AdditionalConfiguration"), Field.AdditionalConfiguration);
				double TypeNum = 0.0;
				if (GetNumber(*FieldObj, TEXT("FieldType"), TypeNum)) { Field.FieldType = (int32)TypeNum; }
				Asset->GoNorthFields.Add(Field);
			}
		}
	}
	TArray<TSharedPtr<FJsonValue>> Tags;
	if (GetArray(Root, TEXT("Tags"), Tags))
	{
		for (const TSharedPtr<FJsonValue>& Tag : Tags)
		{
			FString TagText;
			if (Tag->TryGetString(TagText)) { Asset->GoNorthTags.Add(TagText); }
		}
	}

	// Dialog graph (present on NPC exports).
	TSharedPtr<FJsonObject> Dialog;
	if (const TSharedPtr<FJsonObject>* D = nullptr; Root->TryGetObjectField(TEXT("Dialog"), D) && D) { Dialog = *D;
		TArray<TSharedPtr<FJsonValue>> Links;
		if (GetArray(Dialog, TEXT("Link"), Links))
		{
			for (const TSharedPtr<FJsonValue>& LinkValue : Links)
			{
				if (const TSharedPtr<FJsonObject>* LinkObj = nullptr; LinkValue->TryGetObject(LinkObj) && LinkObj)
				{
					FGoNorthDialogLink Link;
					GetString(*LinkObj, TEXT("SourceNodeId"), Link.SourceNodeId);
					GetString(*LinkObj, TEXT("SourceNodePort"), Link.SourceNodePort);
					GetString(*LinkObj, TEXT("TargetNodeId"), Link.TargetNodeId);
					GetString(*LinkObj, TEXT("TargetNodePort"), Link.TargetNodePort);
					GetString(*LinkObj, TEXT("Label"), Link.Label);
					Asset->GoNorthDialogLinks.Add(Link);
				}
			}
		}
		struct Entry { const TCHAR* Key; const TCHAR* Kind; };
		for (const Entry& E : { Entry{TEXT("PlayerText"), TEXT("PlayerText")}, Entry{TEXT("NpcText"), TEXT("NpcText")},
			Entry{TEXT("Choice"), TEXT("Choice")}, Entry{TEXT("Action"), TEXT("Action")},
			Entry{TEXT("Condition"), TEXT("Condition")}, Entry{TEXT("Reference"), TEXT("Reference")} })
		{
			TArray<TSharedPtr<FJsonValue>> Nodes;
			if (GetArray(Dialog, E.Key, Nodes))
			{
				for (const TSharedPtr<FJsonValue>& NodeValue : Nodes)
				{
					if (const TSharedPtr<FJsonObject>* NodeObj = nullptr; NodeValue->TryGetObject(NodeObj) && NodeObj)
					{
						Asset->GoNorthDialogNodes.Add(MakeNode(*NodeObj, E.Kind));
					}
				}
			}
		}
	}

	// State machine (present on NPC exports).
	TSharedPtr<FJsonObject> StateMachine;
	if (const TSharedPtr<FJsonObject>* SM = nullptr; Root->TryGetObjectField(TEXT("StateMachine"), SM) && SM) { StateMachine = *SM;
		TArray<TSharedPtr<FJsonValue>> States;
		if (GetArray(StateMachine, TEXT("State"), States))
		{
			for (const TSharedPtr<FJsonValue>& StateValue : States)
			{
				if (const TSharedPtr<FJsonObject>* StateObj = nullptr; StateValue->TryGetObject(StateObj) && StateObj)
				{
					FGoNorthState State;
					GetString(*StateObj, TEXT("Id"), State.Id);
					GetString(*StateObj, TEXT("Name"), State.Name);
					GetString(*StateObj, TEXT("Description"), State.Description);
					GetString(*StateObj, TEXT("ScriptName"), State.ScriptName);
					GetString(*StateObj, TEXT("ScriptCode"), State.ScriptCode);
					double ScriptType = 0.0;
					if (GetNumber(*StateObj, TEXT("ScriptType"), ScriptType)) { State.ScriptType = (int32)ScriptType; }
					Asset->GoNorthStates.Add(State);
				}
			}
		}
		TArray<TSharedPtr<FJsonValue>> Transitions;
		if (GetArray(StateMachine, TEXT("Link"), Transitions))
		{
			for (const TSharedPtr<FJsonValue>& TransValue : Transitions)
			{
				if (const TSharedPtr<FJsonObject>* TransObj = nullptr; TransValue->TryGetObject(TransObj) && TransObj)
				{
					FGoNorthTransition Trans;
					GetString(*TransObj, TEXT("SourceNodeId"), Trans.SourceNodeId);
					GetString(*TransObj, TEXT("TargetNodeId"), Trans.TargetNodeId);
					GetString(*TransObj, TEXT("Label"), Trans.Label);
					Asset->GoNorthTransitions.Add(Trans);
				}
			}
		}
	}

	const FString AssetName = TEXT("GN_") + Sanitize(Name);
	const FString PackagePath = DestinationPath.IsEmpty() ? TEXT("/Game/GoNorth") : DestinationPath;
	const FString PackageName = PackagePath / AssetName;
	UPackage* Package = CreatePackage(*PackageName);
	UGoNorthObjectDataAsset* Created = NewObject<UGoNorthObjectDataAsset>(Package, UGoNorthObjectDataAsset::StaticClass(), *AssetName, RF_Public | RF_Standalone);
	Created->GoNorthId = Asset->GoNorthId;
	Created->GoNorthName = Asset->GoNorthName;
	Created->GoNorthProjectId = Asset->GoNorthProjectId;
	Created->GoNorthTemplateId = Asset->GoNorthTemplateId;
	Created->GoNorthTags = Asset->GoNorthTags;
	Created->GoNorthFields = Asset->GoNorthFields;
	Created->IsPlayerNpc = Asset->IsPlayerNpc;
	Created->GoNorthDialogNodes = Asset->GoNorthDialogNodes;
	Created->GoNorthDialogLinks = Asset->GoNorthDialogLinks;
	Created->GoNorthStates = Asset->GoNorthStates;
	Created->GoNorthTransitions = Asset->GoNorthTransitions;
	Package->MarkPackageDirty();
	FString Filename;
	FPackageName::TryConvertLongPackageNameToFilename(PackageName, Filename);
	if (!Filename.EndsWith(TEXT(".uasset"))) { Filename += TEXT(".uasset"); }
	if (UPackage::SavePackage(Package, Created, *Filename, FSavePackageArgs()))
	{
		CreatedPaths.Add(Created->GetPathName());
		UE_LOG(LogTemp, Display, TEXT("GoNorthImporter: imported %s -> %s"), *FilePath, *Created->GetPathName());
	}
	return CreatedPaths;
}

TArray<FString> UGoNorthImporter::ImportGoNorthDirectory(const FString& DirectoryPath, const FString& DestinationPath)
{
	TArray<FString> CreatedPaths;
	TArray<FString> Files;
	IFileManager::Get().FindFiles(Files, *FPaths::Combine(DirectoryPath, TEXT("*.json")), true, false);
	for (const FString& File : Files)
	{
		for (const FString& Path : ImportGoNorthFile(FPaths::Combine(DirectoryPath, File), DestinationPath)) { CreatedPaths.Add(Path); }
	}
	return CreatedPaths;
}
