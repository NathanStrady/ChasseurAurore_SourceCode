// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstance.h"
#include "GridShapeDefinition.generated.h"

/**
 * Data asset describing the visual definition of a grid cell shape
 * (e.g. square, hexagon): 3D mesh, flat mesh, and their materials.
 */
UCLASS(DisplayName="Grid Shape Definition", meta=(ToolTip="Data asset describing the visual definition of a grid cell shape"))
class GRIDSYSTEM_API UGridShapeDefinition : public UDataAsset
{
	GENERATED_BODY()
	
public:
	/** Mesh dimensions in Unreal units (cm). Used to compute spacing between cells. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite,
		meta = (ToolTip = "Mesh dimensions in Unreal units (cm). Used to compute spacing between cells."))
	FVector MeshSize = FVector(100.0f, 100.0f, 100.0f);
	
	/** 3D mesh of the cell (with volume). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite,
		meta = (ToolTip = "3D mesh of the cell (with volume)."))
	TObjectPtr<UStaticMesh> Mesh;
	
	/** Material applied to the 3D mesh. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite,
		meta = (ToolTip = "Material applied to the 3D mesh."))
	TObjectPtr<UMaterialInstance> MeshMaterial;
	
	/** Flat (2D, ground-level) mesh used to display the grid / highlights. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite,
		meta = (ToolTip = "Flat (2D, ground-level) mesh used to display the grid / highlights."))
	TObjectPtr<UStaticMesh> FlatMesh;
	
	/** Material for the flat cell. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite,
		meta = (ToolTip = "Material for the flat cell."))
	TObjectPtr<UMaterialInstance> FlatMaterial;
};
