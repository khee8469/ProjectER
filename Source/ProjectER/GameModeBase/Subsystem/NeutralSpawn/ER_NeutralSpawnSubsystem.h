// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "ER_NeutralSpawnSubsystem.generated.h"

class AActor;
class ACharacter;
class ABaseMonster;
struct FNeutralClassConfig;

USTRUCT(BlueprintType)
struct FNeutralInfo
{
	GENERATED_BODY()

public:
	TWeakObjectPtr<AActor> SpawnPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<ACharacter> NeutralActorClass;

	TWeakObjectPtr<ABaseMonster> SpawnedActor;

	FTimerHandle RespawnTimer;

	FName DAName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RespawnDelay = 5.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float InitialSpawnDelay = 0.f;

	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bIsSpawned = false;
};

// InitialSpawnDelay가 같은 스폰 지점 묶음 (웨이브)
struct FNeutralWave
{
	// 카운트다운 종료 기준 스폰 딜레이
	float SpawnDelay = 0.f;

	// 이 웨이브에 속한 스폰 지점 번호
	TArray<int32> PointIndices;

	// 아직 미리 스폰하지 않은 스폰 지점 번호
	TArray<int32> PreSpawnQueue;

	FTimerHandle PreSpawnTimer;
	FTimerHandle ActivateTimer;

	bool bActivated = false;
};

UCLASS()
class PROJECTER_API UER_NeutralSpawnSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	void InitializeSpawnPoints(TMap<FName, FNeutralClassConfig>& NeutralClass);
	void StartRespawnNeutral(const int32 SpawnPointIdx);
	void FirstSpawnNeutral();
	// 게임 시작 카운트다운 동안 미리 스폰
	void PreSpawnFirstWave();
	void SetFalsebIsSpawned(const int32 SpawnPointIdx);

	void RegisterPoint(AActor* Point);
	void UnregisterPoint(AActor* Point);

	void TEMP_SpawnNeutrals();
	void TEMP_NeutralsALLDespawn();

private:
	void SpawnMonsterInternal(FNeutralInfo& Info, int32 SpawnPointIdx, bool bPreSpawn = false);
	void OnMonsterDataLoadedForSpawn(int32 SpawnPointIdx, FPrimaryAssetId AssetId, FTransform SpawnTM, bool bPreSpawn);

	void BuildWaves();
	void PreSpawnWave(int32 WaveIdx);
	void ProcessPreSpawnQueue(int32 WaveIdx);
	void ActivateWave(int32 WaveIdx);
	bool IsPointWaveActivated(int32 SpawnPointIdx) const;


public:
	TArray<TWeakObjectPtr<AActor>> Points;

private:

	UPROPERTY()
	TMap<int32, FNeutralInfo> NeutralSpawnMap;

	UPROPERTY()
	bool bIsInitialized = false;

	TArray<FNeutralWave> Waves;
	// 프레임당 스폰 수
	int32 PreSpawnPerFrame = 4;
	// 몇 초 전부터 미리 스폰할지
	float PreSpawnLeadTime = 5.f;
};
